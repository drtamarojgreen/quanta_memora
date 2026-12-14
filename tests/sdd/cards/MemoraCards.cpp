#include "../sdd.h"
#include "TemplateGenerator.h"
#include "TemplateLoader.h"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace fs = std::filesystem;
using namespace Sorrel::Sdd;

namespace {

fs::path resolveRepoFile(const std::string& relative_path) {
    const char* root = std::getenv("MEMORA_REPO_ROOT");
    if (root && *root) {
        fs::path candidate = fs::path(root) / relative_path;
        if (fs::exists(candidate)) {
            return candidate;
        }
    }
    return fs::path(relative_path);
}

std::string readFileText(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

} // namespace

// ==================================================================
// Harness self-test cards (proving the SDD harness can fail)
// ==================================================================

SDD_CARD(selftest_reports) {
    ctx.actual("Value", ctx.given("Input"));
}

SDD_CARD(selftest_crash) {
    ctx.actual("Value", "reached");
    std::abort();
}

SDD_CARD(selftest_segfault) {
    ctx.actual("Value", "reached");
    volatile int* ptr = nullptr;
    *ptr = 1;
}

SDD_CARD(selftest_hang) {
    std::this_thread::sleep_for(std::chrono::seconds(30));
    ctx.actual("Value", "reached");
}

SDD_CARD(selftest_throw) {
    throw std::runtime_error("deliberate");
}

SDD_CARD(selftest_exit) {
    std::exit(0);
}

SDD_CARD(selftest_nothing) {
    (void)ctx;
}

SDD_CARD(selftest_stray_file) {
    const std::string marker = ctx.given("Marker");
    const bool already_exists = fs::exists("left_behind.txt");
    {
        std::ofstream out("left_behind.txt");
        out << marker;
    }
    std::ifstream in("left_behind.txt");
    std::string read_back;
    std::getline(in, read_back);
    ctx.actual("Value", !already_exists);
    ctx.actual("Isolated", read_back);
}

// ==================================================================
// TissDB & SQL template loading cards
// ==================================================================

SDD_CARD(tissdb_load_sql_script) {
    const fs::path sql_path = resolveRepoFile(ctx.given("SqlFile"));
    const std::string db_dir = "tissdb_load_test";
    TemplateLoader loader(sql_path.string(), db_dir, true);

    ctx.actual("TableExists", loader.store().hasTable("templates"));
    ctx.actual("TemplateCount", loader.templateCount());
    ctx.actual("SddTemplateCount", loader.listTemplatesByCategory("sdd").size());
}

SDD_CARD(tissdb_persistence_roundtrip) {
    const fs::path sql_path = resolveRepoFile(ctx.given("SqlFile"));
    const std::string template_key = ctx.given("TemplateKey");
    const std::string expected_marker = ctx.given("Marker");
    const std::string db_dir = "tissdb_persist_test";

    {
        TemplateLoader writer(sql_path.string(), db_dir, true);
        writer.store().shutdown();
    }

    TemplateLoader reader = TemplateLoader::fromDatabase(db_dir);
    const bool has_tpl = reader.hasTemplate(template_key);
    const std::string content = has_tpl ? reader.getTemplate(template_key) : "";

    ctx.actual("HasTemplate", has_tpl);
    ctx.actual("ContainsMarker", content.find(expected_marker) != std::string::npos);
}

SDD_CARD(tissdb_query_category) {
    const fs::path sql_path = resolveRepoFile(ctx.given("SqlFile"));
    const std::string category = ctx.given("Category");
    const std::string expected_key = ctx.given("ExpectedKey");

    TemplateLoader loader(sql_path.string(), "tissdb_cat_test", true);
    const auto keys = loader.listTemplatesByCategory(category);
    bool found = false;
    for (const auto& k : keys) {
        if (k == expected_key) {
            found = true;
            break;
        }
    }

    ctx.actual("CategoryCount", keys.size());
    ctx.actual("HasExpectedKey", found);
}

SDD_CARD(tissdb_missing_key) {
    const fs::path sql_path = resolveRepoFile(ctx.given("SqlFile"));
    const std::string missing_key = ctx.given("MissingKey");

    TemplateLoader loader(sql_path.string(), "tissdb_missing_test", true);
    bool threw = false;
    try {
        (void)loader.getTemplate(missing_key);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    ctx.actual("ThrowsOutOfRange", threw);
}

// ==================================================================
// StringUtils & template substitution cards
// ==================================================================

SDD_CARD(string_utils_check) {
    const std::string fn = ctx.given("Function");
    const std::string input = ctx.given("Input");
    std::string output;

    if (fn == "capitalize") output = StringUtils::capitalize(input);
    else if (fn == "toUpper") output = StringUtils::toUpper(input);
    else if (fn == "toLower") output = StringUtils::toLower(input);
    else if (fn == "camelToSnake") output = StringUtils::camelToSnake(input);
    else if (fn == "escapeSql") output = StringUtils::escapeSql(input);

    ctx.actual("Output", output);
}

SDD_CARD(template_substitution_check) {
    const fs::path sql_path = resolveRepoFile(ctx.given("SqlFile"));
    const std::string template_key = ctx.given("TemplateKey");
    const std::string author = ctx.given("Author");
    const std::string version = ctx.given("Version");

    TemplateLoader loader(sql_path.string(), "tissdb_sub_test", true);
    std::map<std::string, std::string> subs = {
        {"{{project_name}}", "demo_app"},
        {"{{class_name}}", "Demo_app"},
        {"{{description}}", "Demo description"},
        {"{{goal}}", "Demo goal"},
        {"{{author}}", author},
        {"{{version}}", version},
    };
    const std::string rendered = loader.getAndSubstitute(template_key, subs);

    ctx.actual("ContainsAuthor", rendered.find(author) != std::string::npos);
    ctx.actual("ContainsVersion", rendered.find(version) != std::string::npos);
    ctx.actual("HasUnresolvedPlaceholder", rendered.find("{{") != std::string::npos);
}

// ==================================================================
// Project & SDD configuration generation cards
// ==================================================================

SDD_CARD(generate_console_app) {
    const fs::path sql_path = resolveRepoFile(ctx.given("SqlFile"));
    const std::string project_name = ctx.given("ProjectName");
    const std::string version = ctx.given("Version");

    TemplateLoader loader(sql_path.string(), "tissdb_console_test", true);
    ProjectConfig cfg;
    cfg.name = project_name;
    cfg.className = StringUtils::capitalize(project_name);
    cfg.description = "SDD verified console application";
    cfg.goal = "Verify TissDB-backed template generation";
    cfg.author = "Memora SDD";
    cfg.version = version;
    cfg.type = ProjectType::CONSOLE_APP;
    cfg.useCMake = true;
    cfg.includeTests = true;
    cfg.includeSddTests = false;
    cfg.includeGitIgnore = true;

    TemplateGenerator generator(cfg, loader);
    generator.generateProject();

    const std::string readme = readFileText(fs::path(project_name) / "README.md");
    ctx.actual("HasMain", fs::exists(fs::path(project_name) / "src/main.cpp"));
    ctx.actual("HasHeader", fs::exists(fs::path(project_name) / ("include/" + project_name + ".h")));
    ctx.actual("HasImpl", fs::exists(fs::path(project_name) / ("src/" + project_name + ".cpp")));
    ctx.actual("HasCMake", fs::exists(fs::path(project_name) / "CMakeLists.txt"));
    ctx.actual("HasReadme", fs::exists(fs::path(project_name) / "README.md"));
    ctx.actual("HasLicense", fs::exists(fs::path(project_name) / "LICENSE"));
    ctx.actual("HasGitIgnore", fs::exists(fs::path(project_name) / ".gitignore"));
    ctx.actual("ReadmeContainsVersion", readme.find(version) != std::string::npos);
}

SDD_CARD(generate_header_only_lib) {
    const fs::path sql_path = resolveRepoFile(ctx.given("SqlFile"));
    const std::string project_name = ctx.given("ProjectName");

    TemplateLoader loader(sql_path.string(), "tissdb_header_test", true);
    ProjectConfig cfg;
    cfg.name = project_name;
    cfg.className = StringUtils::capitalize(project_name);
    cfg.type = ProjectType::HEADER_ONLY;
    cfg.useCMake = true;

    TemplateGenerator generator(cfg, loader);
    generator.generateProject();

    ctx.actual("HasHeader", fs::exists(fs::path(project_name) / ("include/" + project_name + ".h")));
    ctx.actual("HasSrcDir", fs::exists(fs::path(project_name) / "src"));
}

SDD_CARD(generate_sdd_configuration) {
    const fs::path sql_path = resolveRepoFile(ctx.given("SqlFile"));
    const std::string project_name = ctx.given("ProjectName");
    const std::string mode = ctx.given("Mode");

    TemplateLoader loader(sql_path.string(), "tissdb_sdd_gen_test", true);
    ProjectConfig cfg;
    cfg.name = project_name;
    cfg.className = StringUtils::capitalize(project_name);
    cfg.description = "Project with SORREL SDD tests";
    cfg.goal = "Verify SDD template generation";
    cfg.author = "Memora SDD";
    cfg.version = "1.2.3";
    cfg.useCMake = true;
    cfg.includeSddTests = true;
    cfg.type = (mode == "standalone") ? ProjectType::SDD_TEST_SUITE : ProjectType::CONSOLE_APP;

    TemplateGenerator generator(cfg, loader);
    generator.generateProject();

    const fs::path sdd = fs::path(project_name) / "tests/sdd";
    const std::string cmake_txt = readFileText(fs::path(project_name) / "CMakeLists.txt");

    ctx.actual("HasSddHeader", fs::exists(sdd / "sdd.h"));
    ctx.actual("HasFactUtils", fs::exists(sdd / "fact_utils.h") && fs::exists(sdd / "fact_utils.cpp"));
    ctx.actual("HasRunner", fs::exists(sdd / "sdd_runner.cpp"));
    ctx.actual("HasCards", fs::exists(sdd / ("cards/" + cfg.className + "Cards.cpp")));
    ctx.actual("HasProjectFacts", fs::exists(sdd / ("facts/" + project_name + ".facts")));
    ctx.actual("HasBypassFacts", fs::exists(sdd / "facts/bypass.facts"));
    ctx.actual("HasCheckins", fs::exists(sdd / "sorrel_checkins.md"));
    ctx.actual("HasCheckouts", fs::exists(sdd / "sorrel_checkouts.md"));
    ctx.actual("HasSuiteSh", fs::exists(sdd / "run_sdd_suite.sh"));
    ctx.actual("HasSuitePs1", fs::exists(sdd / "run_sdd_suite.ps1"));
    ctx.actual("HasSelftestSh", fs::exists(sdd / "selftest/run_selftest.sh"));
    ctx.actual("HasSelftestPs1", fs::exists(sdd / "selftest/run_selftest.ps1"));
    ctx.actual("CMakeHasSddTarget", cmake_txt.find(project_name + "_sdd_tests") != std::string::npos);
}

SDD_CARD(compile_and_run_generated_sdd) {
    const fs::path sql_path = resolveRepoFile(ctx.given("SqlFile"));
    const std::string project_name = ctx.given("ProjectName");

    TemplateLoader loader(sql_path.string(), "tissdb_sdd_compile_test", true);
    ProjectConfig cfg;
    cfg.name = project_name;
    cfg.className = StringUtils::capitalize(project_name);
    cfg.description = "Compile-verified SDD project";
    cfg.goal = "Verify generated SDD tests compile and execute";
    cfg.author = "Memora SDD";
    cfg.version = "2.5.0";
    cfg.type = ProjectType::SDD_TEST_SUITE;
    cfg.includeSddTests = true;
    cfg.useCMake = true;

    TemplateGenerator generator(cfg, loader);
    generator.generateProject();

    const fs::path sdd = fs::path(project_name) / "tests/sdd";
#ifdef _WIN32
    const fs::path bin = fs::path(project_name) / "generated_sdd_runner.exe";
#else
    const fs::path bin = fs::path(project_name) / "generated_sdd_runner";
#endif

    const std::string compile_cmd =
        "g++ -std=c++17 -I\"" + sdd.string() + "\" "
        "\"" + (sdd / "sdd_runner.cpp").string() + "\" "
        "\"" + (sdd / "fact_utils.cpp").string() + "\" "
        "\"" + (sdd / ("cards/" + cfg.className + "Cards.cpp")).string() + "\" "
        "-o \"" + bin.string() + "\"";

    int compile_rc = std::system(compile_cmd.c_str());
    int run_rc = -1;
    if (compile_rc == 0 && fs::exists(bin)) {
        const fs::path facts = sdd / ("facts/" + project_name + ".facts");
#ifdef _WIN32
        const std::string run_cmd =
            "\"\"" + fs::absolute(bin).string() + "\" \"" + fs::absolute(facts).string() + "\"\"";
#else
        const std::string run_cmd =
            "\"" + fs::absolute(bin).string() + "\" \"" + fs::absolute(facts).string() + "\"";
#endif
        run_rc = std::system(run_cmd.c_str());
    }

    ctx.actual("CompileExitCode", compile_rc);
    ctx.actual("RunExitCode", run_rc);
}
