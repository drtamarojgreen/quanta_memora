#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

/**
 * Unified Build System for Quanta Memora
 *
 * Orchestrates TissDB installation, CMake compilation (template_generator,
 * memora_tissdb_loader, CBT apps, unit tests, and SORREL SDD tests), and
 * SQL template loading into TissDB.
 */
class ProjectBuilder {
private:
    std::string build_dir = "build";

    int runCommand(const std::string& command) {
        std::cout << "Command: " << command << std::endl;
        return std::system(command.c_str());
    }

    bool ensureTissDBInstalled() {
        if (fs::exists("third_party/tissdb/storage/lsm_tree.h")) {
            return true;
        }
        std::cout << "TissDB not found in third_party/tissdb. Installing..." << std::endl;
#ifdef _WIN32
        return runCommand("powershell -ExecutionPolicy Bypass -File scripts/install_tissdb.ps1") == 0;
#else
        return runCommand("sh scripts/install_tissdb.sh") == 0;
#endif
    }

    bool configureCMake() {
        return runCommand("cmake -S . -B " + build_dir) == 0;
    }

public:
    bool buildAll() {
        if (!ensureTissDBInstalled()) {
            std::cerr << "Failed to install TissDB." << std::endl;
            return false;
        }
        if (!configureCMake()) {
            std::cerr << "CMake configuration failed." << std::endl;
            return false;
        }
        int rc = runCommand("cmake --build " + build_dir + " --parallel");
        return rc == 0;
    }

    bool buildSpecific(const std::string& target) {
        if (!ensureTissDBInstalled()) return false;
        if (!fs::exists(build_dir + "/CMakeCache.txt") && !configureCMake()) return false;
        return runCommand("cmake --build " + build_dir + " --target " + target + " --parallel") == 0;
    }

    bool loadTemplatesIntoTissDB() {
        return buildSpecific("load_tissdb_templates");
    }

    bool runTests() {
        if (!buildSpecific("run_tests")) return false;
        if (!buildSpecific("memora_sdd_tests")) return false;
        return runCommand("ctest --test-dir " + build_dir + " --output-on-failure") == 0;
    }

    bool runSddTestsOnly() {
#ifdef _WIN32
        return runCommand("powershell -ExecutionPolicy Bypass -File tests/sdd/run_sdd_suite.ps1") == 0;
#else
        return runCommand("bash tests/sdd/run_sdd_suite.sh") == 0;
#endif
    }

    void clean() {
        std::error_code ec;
        if (fs::exists(build_dir)) {
            fs::remove_all(build_dir, ec);
            std::cout << "Removed: " << build_dir << std::endl;
        }
        std::cout << "Clean complete." << std::endl;
    }

    void run() {
        while (true) {
            std::cout << "\n========================================\n"
                      << "       QUANTA MEMORA BUILD SYSTEM\n"
                      << "========================================\n"
                      << "1. Install TissDB & Build All Targets\n"
                      << "2. Load SQL/templates.sql into TissDB\n"
                      << "3. Run All Tests (Unit + SORREL SDD)\n"
                      << "4. Run SORREL SDD Suite Only\n"
                      << "5. Build Specific CMake Target\n"
                      << "6. Clean Build Directory\n"
                      << "7. Exit\n"
                      << "Choose an option (1-7): ";
            std::string choice;
            if (!std::getline(std::cin, choice)) break;

            if (choice == "1") {
                buildAll();
            } else if (choice == "2") {
                loadTemplatesIntoTissDB();
            } else if (choice == "3") {
                runTests();
            } else if (choice == "4") {
                runSddTestsOnly();
            } else if (choice == "5") {
                std::cout << "Targets: template_generator, memora_tissdb_loader, run_tests, memora_sdd_tests, "
                             "thought_record_journal, mood_emotion_tracker, cognitive_distortion_identifier\n"
                          << "Enter target name: ";
                std::string target;
                std::getline(std::cin, target);
                buildSpecific(target);
            } else if (choice == "6") {
                clean();
            } else if (choice == "7") {
                break;
            } else {
                std::cout << "Invalid choice. Please select 1-7.\n";
            }
        }
    }
};

int main(int argc, char* argv[]) {
    ProjectBuilder builder;
    if (argc >= 2) {
        std::string cmd = argv[1];
        if (cmd == "all") return builder.buildAll() ? 0 : 1;
        if (cmd == "load-db") return builder.loadTemplatesIntoTissDB() ? 0 : 1;
        if (cmd == "test") return builder.runTests() ? 0 : 1;
        if (cmd == "sdd") return builder.runSddTestsOnly() ? 0 : 1;
        if (cmd == "clean") { builder.clean(); return 0; }
    }
    builder.run();
    return 0;
}
