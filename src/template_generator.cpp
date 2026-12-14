#include "TemplateGenerator.h"

#include <iostream>
#include <string>

namespace {

void printUsage(const char* prog) {
    std::cout << "Usage: " << prog << " [options]\n\n"
              << "Options:\n"
              << "  --sql <file>          TissDB SQL script for templates (default: SQL/templates.sql)\n"
              << "  --db-dir <dir>        TissDB data directory (default: data/tissdb)\n"
              << "  --no-reload           Query existing TissDB without re-executing the SQL script\n"
              << "  --list-templates      List all template keys stored in TissDB and exit\n"
              << "  --non-interactive     Generate project using CLI flags/defaults without prompts\n"
              << "  --name <name>         Project name\n"
              << "  --description <text>  Project description\n"
              << "  --goal <text>         Project goal\n"
              << "  --author <name>       Author name\n"
              << "  --version <ver>       Version string (default: 1.0.0)\n"
              << "  --type <type>         console | static | shared | header | gui | test | sdd\n"
              << "  --cmake               Use CMake (default)\n"
              << "  --makefile            Use Makefile\n"
              << "  --tests               Include unit tests\n"
              << "  --sdd                 Include SORREL SDD test configuration\n"
              << "  -h, --help            Show this help message\n";
}

ProjectType parseProjectType(const std::string& type_str) {
    std::string lower = StringUtils::toLower(type_str);
    if (lower == "static" || lower == "static_library") return ProjectType::STATIC_LIBRARY;
    if (lower == "shared" || lower == "shared_library") return ProjectType::SHARED_LIBRARY;
    if (lower == "header" || lower == "header_only") return ProjectType::HEADER_ONLY;
    if (lower == "gui" || lower == "gui_app") return ProjectType::GUI_APP;
    if (lower == "test" || lower == "unit_test") return ProjectType::UNIT_TEST;
    if (lower == "sdd" || lower == "sdd_test_suite") return ProjectType::SDD_TEST_SUITE;
    return ProjectType::CONSOLE_APP;
}

ProjectConfig getProjectConfigInteractive() {
    ProjectConfig config;
    std::string input;

    std::cout << "=== Advanced C++ Template Generator (TissDB-backed) ===\n\n";

    std::cout << "Enter project name (e.g., graph_analyzer, json_parser): ";
    std::getline(std::cin, config.name);
    if (config.name.empty()) {
        config.name = "my_project";
    }
    config.className = StringUtils::capitalize(config.name);

    std::cout << "Enter project description: ";
    std::getline(std::cin, config.description);

    std::cout << "Enter project goal: ";
    std::getline(std::cin, config.goal);

    std::cout << "Enter author name: ";
    std::getline(std::cin, config.author);
    if (config.author.empty()) {
        config.author = "Unknown Author";
    }

    std::cout << "Enter version (default: 1.0.0): ";
    std::getline(std::cin, config.version);
    if (config.version.empty()) {
        config.version = "1.0.0";
    }

    std::cout << "\nSelect project type:\n";
    std::cout << "1. Console Application\n";
    std::cout << "2. Static Library\n";
    std::cout << "3. Shared Library\n";
    std::cout << "4. Header-Only Library\n";
    std::cout << "5. GUI Application\n";
    std::cout << "6. Unit Test Framework\n";
    std::cout << "7. SORREL SDD Test Suite Configuration\n";
    std::cout << "Choice (1-7): ";
    std::getline(std::cin, input);

    if (!input.empty()) {
        switch (input[0]) {
            case '2': config.type = ProjectType::STATIC_LIBRARY; break;
            case '3': config.type = ProjectType::SHARED_LIBRARY; break;
            case '4': config.type = ProjectType::HEADER_ONLY; break;
            case '5': config.type = ProjectType::GUI_APP; break;
            case '6': config.type = ProjectType::UNIT_TEST; break;
            case '7':
                config.type = ProjectType::SDD_TEST_SUITE;
                config.includeSddTests = true;
                break;
            default: config.type = ProjectType::CONSOLE_APP; break;
        }
    }

    std::cout << "\nUse CMake? (y/N): ";
    std::getline(std::cin, input);
    config.useCMake = (input == "y" || input == "Y" || input == "yes");

    if (config.type != ProjectType::SDD_TEST_SUITE) {
        std::cout << "Include unit tests? (y/N): ";
        std::getline(std::cin, input);
        config.includeTests = (input == "y" || input == "Y" || input == "yes");

        std::cout << "Include SORREL SDD tests configuration? (y/N): ";
        std::getline(std::cin, input);
        config.includeSddTests = (input == "y" || input == "Y" || input == "yes");
    }

    std::cout << "Include .gitignore? (Y/n): ";
    std::getline(std::cin, input);
    config.includeGitIgnore = !(input == "n" || input == "N" || input == "no");

    if (config.type != ProjectType::SDD_TEST_SUITE) {
        std::cout << "Include Likert Scale module for surveys? (y/N): ";
        std::getline(std::cin, input);
        config.includeLikertScale = (input == "y" || input == "Y" || input == "yes");

        std::cout << "Include a Data Dictionary file? (y/N): ";
        std::getline(std::cin, input);
        config.includeDataDictionary = (input == "y" || input == "Y" || input == "yes");

        std::cout << "Include a PRIVACY_POLICY.md file? (y/N): ";
        std::getline(std::cin, input);
        config.includePrivacyPolicy = (input == "y" || input == "Y" || input == "yes");
    }

    return config;
}

} // namespace

#ifndef TEMPLATE_GENERATOR_TEST
int main(int argc, char* argv[]) {
    std::string sql_file = "SQL/templates.sql";
    std::string db_dir = "data/tissdb";
    bool no_reload = false;
    bool list_templates = false;
    bool non_interactive = false;
    ProjectConfig cli_config;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "--sql" && i + 1 < argc) {
            sql_file = argv[++i];
        } else if (arg == "--db-dir" && i + 1 < argc) {
            db_dir = argv[++i];
        } else if (arg == "--no-reload") {
            no_reload = true;
        } else if (arg == "--list-templates") {
            list_templates = true;
        } else if (arg == "--non-interactive") {
            non_interactive = true;
        } else if (arg == "--name" && i + 1 < argc) {
            cli_config.name = argv[++i];
            cli_config.className = StringUtils::capitalize(cli_config.name);
        } else if (arg == "--description" && i + 1 < argc) {
            cli_config.description = argv[++i];
        } else if (arg == "--goal" && i + 1 < argc) {
            cli_config.goal = argv[++i];
        } else if (arg == "--author" && i + 1 < argc) {
            cli_config.author = argv[++i];
        } else if (arg == "--version" && i + 1 < argc) {
            cli_config.version = argv[++i];
        } else if (arg == "--type" && i + 1 < argc) {
            cli_config.type = parseProjectType(argv[++i]);
            if (cli_config.type == ProjectType::SDD_TEST_SUITE) {
                cli_config.includeSddTests = true;
            }
        } else if (arg == "--cmake") {
            cli_config.useCMake = true;
        } else if (arg == "--makefile") {
            cli_config.useCMake = false;
        } else if (arg == "--tests") {
            cli_config.includeTests = true;
        } else if (arg == "--sdd") {
            cli_config.includeSddTests = true;
        } else {
            std::cerr << "Unknown or incomplete option: " << arg << "\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    try {
        TemplateLoader loader = no_reload
            ? TemplateLoader::fromDatabase(db_dir)
            : TemplateLoader(sql_file, db_dir, true);

        if (list_templates) {
            for (const auto& key : loader.listTemplateKeys()) {
                std::cout << key << "\n";
            }
            return 0;
        }

        ProjectConfig config = non_interactive ? cli_config : getProjectConfigInteractive();

        TemplateGenerator generator(config, loader);
        generator.generateProject();

        std::cout << "\n=== Generation Complete ===\n";
        std::cout << "Your '" << config.description << "' project is ready!\n";
        std::cout << "Next steps:\n";
        std::cout << "1. cd " << config.name << "\n";

        if (config.useCMake) {
            std::cout << "2. cmake -S . -B build\n";
            std::cout << "3. cmake --build build\n";
        } else {
            std::cout << "2. make\n";
        }

        if (config.includeSddTests || config.type == ProjectType::SDD_TEST_SUITE) {
            std::cout << "Run SORREL SDD tests: make -C tests/sdd test (or ctest --test-dir build)\n";
        }

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
#endif // TEMPLATE_GENERATOR_TEST
