// Cross-platform SORREL SDD Runner (aligned with quanta_lista and quanta_glia).
// Runs every scenario in the given .facts files. Each runs in its own process and temporary
// directory, so a crash, hang, or stray file is reported about that scenario without terminating
// the rest of the suite.
// Exit status: 0 all passed, 1 some failed, 2 the run itself could not be trusted.

#include "sdd.h"

#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #include <windows.h>
    #include <direct.h>
    #include <process.h>
#else
    #include <signal.h>
    #include <sys/wait.h>
    #include <unistd.h>
#endif

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>

namespace fs = std::filesystem;
using namespace Sorrel::Sdd;
using Util::BypassReview;
using Util::FactReader;
using Util::Scenario;
using Util::ScenarioFile;

namespace Sorrel {
namespace Sdd {

static std::map<std::string, Card>& cards() {
    static std::map<std::string, Card> registry;
    return registry;
}

CardRegistration::CardRegistration(const std::string& name, Card card) {
    cards()[name] = std::move(card);
}

void Context::send(const std::string& line) {
    const std::string out = line + "\n";
#ifdef _WIN32
    if (!report_path_.empty()) {
        std::ofstream rf(report_path_, std::ios::app | std::ios::binary);
        rf.write(out.data(), static_cast<std::streamsize>(out.size()));
        rf.flush();
    }
#else
    if (report_fd_ >= 0) {
        ssize_t ignored = ::write(report_fd_, out.data(), out.size());
        (void)ignored;
    }
#endif
}

static std::string oneLine(std::string text) {
    for (char& c : text) {
        if (c == '\n' || c == '\r') c = ' ';
    }
    return text;
}

std::string Context::given(const std::string& key) {
    auto it = scenario_.given.find(key);
    if (it == scenario_.given.end()) {
        send("FAIL card asked for a fact the file does not give: " + key);
        return "";
    }
    read_.insert(key);
    return it->second;
}

void Context::actual(const std::string& key, const std::string& value) {
    auto it = scenario_.expected.find(key);
    if (it == scenario_.expected.end()) {
        send("FAIL card reported something the file does not expect: " + key + " = " + oneLine(value));
        return;
    }
    if (!reported_.insert(key).second) {
        send("FAIL card reported twice: " + key);
        return;
    }
    if (it->second == value) {
        send("OK " + key);
    } else {
        send("FAIL " + key + ": expected [" + it->second + "], got [" + oneLine(value) + "]");
    }
}

std::string Context::newOutput() {
    std::cout.flush();
    std::cerr.flush();
    std::ifstream in(stdout_path_, std::ios::binary);
    in.seekg(static_cast<std::streamoff>(output_offset_));
    std::stringstream content;
    content << in.rdbuf();
    const std::string text = content.str();
    output_offset_ += text.size();
    return text;
}

void Context::finish() {
    for (const auto& entry : scenario_.given) {
        if (!read_.count(entry.first)) {
            send("FAIL fact never used: " + entry.first);
        }
    }
    for (const auto& entry : scenario_.expected) {
        if (!reported_.count(entry.first)) {
            send("FAIL expectation never evaluated: " + entry.first);
        }
    }
    send("DONE");
}

std::vector<std::string> splitList(const std::string& text) {
    std::vector<std::string> out;
    if (text.empty()) return out;
    std::stringstream stream(text);
    std::string item;
    while (std::getline(stream, item, ',')) {
        out.push_back(item);
    }
    return out;
}

std::string joinList(const std::vector<std::string>& items) {
    std::string out;
    for (size_t i = 0; i < items.size(); ++i) {
        out += (i ? "," : "") + items[i];
    }
    return out;
}

} // namespace Sdd
} // namespace Sorrel

namespace {

struct Outcome {
    bool passed = false;
    std::vector<std::string> problems;
};

#ifdef _WIN32

std::string quoteWindowsArg(const std::string& arg) {
    if (arg.empty()) return "\"\"";
    if (arg.find_first_of(" \t\"") == std::string::npos) return arg;
    std::string quoted = "\"";
    for (char c : arg) {
        if (c == '"') quoted += "\\\"";
        else quoted += c;
    }
    quoted += "\"";
    return quoted;
}

std::string getSelfExecutablePath() {
    char buffer[MAX_PATH];
    DWORD len = GetModuleFileNameA(nullptr, buffer, MAX_PATH);
    if (len == 0 || len >= MAX_PATH) {
        return "";
    }
    return std::string(buffer, len);
}

fs::path createUniqueTempDir() {
    static std::atomic<unsigned long long> counter{0};
    auto tick = std::chrono::steady_clock::now().time_since_epoch().count();
    DWORD pid = GetCurrentProcessId();
    for (int attempt = 0; attempt < 64; ++attempt) {
        fs::path dir = fs::temp_directory_path() /
            ("quanta_sdd_" + std::to_string(pid) + "_" +
             std::to_string(tick) + "_" + std::to_string(++counter));
        std::error_code ec;
        if (fs::create_directories(dir, ec) && !ec) {
            return dir;
        }
    }
    return {};
}

int runChildCardWindows(const std::string& facts_file, size_t scenario_index, const fs::path& work_dir) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
#if defined(_MSC_VER) || defined(__MINGW32__)
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
#endif

    const ScenarioFile file = FactReader::readScenarios(facts_file);
    if (scenario_index >= file.scenarios.size()) {
        return 94;
    }
    const Scenario& scenario = file.scenarios[scenario_index];
    auto it = cards().find(scenario.card);
    if (it == cards().end()) {
        return 95;
    }

    const std::string output_path = (work_dir / ".sdd_stdout").string();
    const std::string report_path = (work_dir / ".sdd_report").string();

    if (_chdir(work_dir.string().c_str()) != 0) {
        return 90;
    }
    if (!std::freopen(output_path.c_str(), "a", stdout)) return 91;
    if (!std::freopen(output_path.c_str(), "a", stderr)) return 92;

    Context context(scenario, -1, output_path, report_path);
    try {
        it->second(context);
    } catch (const std::exception& error) {
        std::ofstream rf(report_path, std::ios::app | std::ios::binary);
        rf << "FAIL threw an exception: " << error.what() << "\n";
        rf.flush();
        _exit(93);
    } catch (...) {
        std::ofstream rf(report_path, std::ios::app | std::ios::binary);
        rf << "FAIL threw an unknown exception\n";
        rf.flush();
        _exit(93);
    }

    context.finish();
    std::cout.flush();
    std::cerr.flush();
    std::exit(0);
}

Outcome runScenario(const std::string& facts_file, size_t scenario_index, const Scenario& scenario, const Card&) {
    Outcome outcome;
    const fs::path directory = createUniqueTempDir();
    if (directory.empty()) {
        outcome.problems.push_back("could not create a temporary directory");
        return outcome;
    }

    const std::string self_exe = getSelfExecutablePath();
    if (self_exe.empty()) {
        outcome.problems.push_back("could not locate runner executable path");
        std::error_code ec;
        fs::remove_all(directory, ec);
        return outcome;
    }

    const fs::path abs_facts = fs::absolute(facts_file);
    std::string cmdline =
        quoteWindowsArg(self_exe) + " --internal-run-card " +
        quoteWindowsArg(abs_facts.string()) + " " +
        std::to_string(scenario_index) + " " +
        quoteWindowsArg(directory.string());

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    std::memset(&si, 0, sizeof(si));
    std::memset(&pi, 0, sizeof(pi));
    si.cb = sizeof(si);

    std::vector<char> cmd_buf(cmdline.begin(), cmdline.end());
    cmd_buf.push_back('\0');

    std::cout.flush();
    BOOL created = CreateProcessA(
        self_exe.c_str(),
        cmd_buf.data(),
        nullptr,
        nullptr,
        FALSE,
        CREATE_NO_WINDOW,
        nullptr,
        nullptr,
        &si,
        &pi);

    if (!created) {
        outcome.problems.push_back("could not spawn scenario process");
        std::error_code ec;
        fs::remove_all(directory, ec);
        return outcome;
    }

    DWORD timeout_ms = static_cast<DWORD>(scenario.timeout_sec) * 1000UL;
    DWORD wait_rc = WaitForSingleObject(pi.hProcess, timeout_ms);
    bool hung = false;
    DWORD exit_code = 0;

    if (wait_rc == WAIT_TIMEOUT) {
        hung = true;
        TerminateProcess(pi.hProcess, 124);
        WaitForSingleObject(pi.hProcess, 2000);
    } else {
        GetExitCodeProcess(pi.hProcess, &exit_code);
    }

    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    bool done = false;
    std::ifstream rf(directory / ".sdd_report");
    std::string line;
    while (std::getline(rf, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "DONE") {
            done = true;
        } else if (line.rfind("FAIL ", 0) == 0) {
            outcome.problems.push_back(line.substr(5));
        }
    }
    rf.close();

    if (hung) {
        outcome.problems.push_back(
            "HUNG: no result within " + std::to_string(scenario.timeout_sec) + " seconds");
    } else if (exit_code >= 0xC0000000UL || exit_code == 3UL) {
        std::ostringstream oss;
        oss << "CRASHED: exit status 0x" << std::hex << exit_code;
        outcome.problems.push_back(oss.str());
    } else if (!done && outcome.problems.empty()) {
        outcome.problems.push_back(
            "stopped early, with exit status " + std::to_string(exit_code));
    } else if (!done && exit_code != 93UL) {
        outcome.problems.push_back(
            "stopped early, with exit status " + std::to_string(exit_code));
    } else if (done && exit_code != 0UL) {
        outcome.problems.push_back(
            "failed while exiting, with status " + std::to_string(exit_code));
    }

    outcome.passed = outcome.problems.empty();

    std::error_code ignored;
    fs::remove_all(directory, ignored);
    return outcome;
}

#else

[[noreturn]] void runInChild(const Scenario& scenario, const Card& card, int report_fd, const fs::path& directory) {
    if (chdir(directory.c_str()) != 0) _exit(90);
    const std::string output_path = (directory / ".sdd_stdout").string();
    if (!std::freopen(output_path.c_str(), "a", stdout)) _exit(91);
    if (!std::freopen(output_path.c_str(), "a", stderr)) _exit(92);
    alarm(static_cast<unsigned>(scenario.timeout_sec));
    Context context(scenario, report_fd, output_path);
    try {
        card(context);
    } catch (const std::exception& error) {
        const std::string line = std::string("FAIL threw an exception: ") + error.what() + "\n";
        ssize_t ignored = ::write(report_fd, line.data(), line.size());
        (void)ignored;
        _exit(93);
    } catch (...) {
        const std::string line = "FAIL threw an unknown exception\n";
        ssize_t ignored = ::write(report_fd, line.data(), line.size());
        (void)ignored;
        _exit(93);
    }
    context.finish();
    std::cout.flush();
    std::cerr.flush();
    std::exit(0);
}

Outcome runScenario(const std::string&, size_t, const Scenario& scenario, const Card& card) {
    Outcome outcome;
    char name[] = "/tmp/quanta_sdd_XXXXXX";
    if (!mkdtemp(name)) {
        outcome.problems.push_back("could not create a temporary directory");
        return outcome;
    }
    const fs::path directory = name;
    int fds[2];
    if (pipe(fds) != 0) {
        outcome.problems.push_back("could not create a pipe");
        return outcome;
    }
    std::cout.flush();
    const pid_t pid = fork();
    if (pid < 0) {
        outcome.problems.push_back("could not fork");
        return outcome;
    }
    if (pid == 0) {
        close(fds[0]);
        runInChild(scenario, card, fds[1], directory);
    }
    close(fds[1]);
    std::string report;
    char buffer[4096];
    ssize_t count;
    while ((count = read(fds[0], buffer, sizeof(buffer))) > 0) {
        report.append(buffer, static_cast<size_t>(count));
    }
    close(fds[0]);
    int status = 0;
    waitpid(pid, &status, 0);

    std::stringstream lines(report);
    std::string line;
    bool done = false;
    while (std::getline(lines, line)) {
        if (line == "DONE") {
            done = true;
        } else if (line.rfind("FAIL ", 0) == 0) {
            outcome.problems.push_back(line.substr(5));
        }
    }
    if (WIFSIGNALED(status)) {
        const int signal_number = WTERMSIG(status);
        outcome.problems.push_back(
            signal_number == SIGALRM
                ? "HUNG: no result within " + std::to_string(scenario.timeout_sec) + " seconds"
                : std::string("CRASHED: ") + strsignal(signal_number));
    } else if (!done && outcome.problems.empty()) {
        outcome.problems.push_back(
            "stopped early, with exit status " + std::to_string(WEXITSTATUS(status)));
    } else if (!done && WEXITSTATUS(status) != 93) {
        outcome.problems.push_back(
            "stopped early, with exit status " + std::to_string(WEXITSTATUS(status)));
    } else if (done && WEXITSTATUS(status) != 0) {
        outcome.problems.push_back(
            "failed while exiting, with status " + std::to_string(WEXITSTATUS(status)));
    }
    outcome.passed = outcome.problems.empty();

    std::error_code ignored;
    fs::remove_all(directory, ignored);
    return outcome;
}

#endif

} // namespace

int main(int argc, char* argv[]) {
#ifdef _WIN32
    if (argc == 5 && std::string(argv[1]) == "--internal-run-card") {
        return runChildCardWindows(argv[2], static_cast<size_t>(std::stoull(argv[3])), fs::path(argv[4]));
    }
#endif

    if (argc >= 2 && std::string(argv[1]) == "--list") {
        for (const auto& entry : cards()) {
            std::cout << entry.first << "\n";
        }
        return 0;
    }

    std::string bypass_file;
    std::vector<std::string> facts_files;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--bypass" && i + 1 < argc) {
            bypass_file = argv[++i];
        } else {
            facts_files.push_back(arg);
        }
    }

    if (facts_files.empty()) {
        std::cerr << "Usage: " << argv[0] << " [--list] [--bypass <bypass.facts>] <facts file>..." << std::endl;
        return 2;
    }

    // Export repo root so cards running in isolated temp directories can still find repo assets
    // (such as SQL/templates.sql) deterministically.
    const std::string repo_root = fs::current_path().string();
#ifdef _WIN32
    _putenv_s("MEMORA_REPO_ROOT", repo_root.c_str());
    _putenv_s("SDD_REPO_ROOT", repo_root.c_str());
#else
    setenv("MEMORA_REPO_ROOT", repo_root.c_str(), 1);
    setenv("SDD_REPO_ROOT", repo_root.c_str(), 1);
#endif

    if (bypass_file.empty() && fs::exists("tests/sdd/facts/bypass.facts")) {
        bypass_file = "tests/sdd/facts/bypass.facts";
    }

    const BypassReview bypass = BypassReview::load(bypass_file);
    if (!bypass.invalid_entries.empty()) {
        std::cout << "--- Bypass Review ---" << std::endl;
        std::cout << "bypass_entries = " << bypass.card_reasons.size() << std::endl;
        std::cout << "bypass_invalid_entries = " << bypass.invalid_entries.size() << std::endl;
        for (const auto& problem : bypass.invalid_entries) {
            std::cerr << "Invalid bypass: " << problem << std::endl;
        }
        std::cerr << "Fix " << bypass.path << " before running the SDD tests." << std::endl;
        return 2;
    }

    bool trustworthy = true;
    int passed = 0;
    int failed = 0;
    int bypassed = 0;

    for (const auto& filepath : facts_files) {
        const ScenarioFile file = FactReader::readScenarios(filepath);
        for (const auto& error : file.errors) {
            std::cerr << "Error: " << error << std::endl;
            trustworthy = false;
        }
        std::cout << "\n" << filepath;
        if (!file.situation.empty()) {
            std::cout << " (" << file.situation << ")";
        }
        std::cout << std::endl;

        for (size_t idx = 0; idx < file.scenarios.size(); ++idx) {
            const auto& scenario = file.scenarios[idx];
            auto bypass_it = bypass.card_reasons.find(scenario.card);
            if (bypass_it != bypass.card_reasons.end()) {
                std::cout << "  BYPASS  " << scenario.name << "  [" << scenario.card
                          << ": " << bypass_it->second << "]" << std::endl;
                ++bypassed;
                continue;
            }

            auto card = cards().find(scenario.card);
            if (card == cards().end()) {
                std::cerr << "Error: no card named " << scenario.card
                          << " for '" << scenario.name << "'" << std::endl;
                trustworthy = false;
                continue;
            }

            const Outcome outcome = runScenario(filepath, idx, scenario, card->second);
            std::cout << (outcome.passed ? "  PASS  " : "  FAIL  ")
                      << scenario.name << "  [" << scenario.spec << "]" << std::endl;
            for (const auto& problem : outcome.problems) {
                std::cout << "        " << problem << std::endl;
            }
            if (outcome.passed) {
                ++passed;
            } else {
                ++failed;
            }
        }
    }

    std::cout << "\nSDD: " << passed << " passed, " << failed << " failed";
    if (bypassed > 0) {
        std::cout << ", " << bypassed << " bypassed";
    }
    std::cout << ", of " << (passed + failed) << " scenarios." << std::endl;

    if (!trustworthy) {
        std::cerr << "The facts could not all be read, so this result cannot be trusted." << std::endl;
        return 2;
    }
    return failed > 0 ? 1 : 0;
}
