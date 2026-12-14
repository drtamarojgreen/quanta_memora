#include "TemplateGenerator.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

namespace StringUtils {

std::string capitalize(const std::string& input) {
    if (input.empty()) return input;
    std::string result = input;
    result[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[0])));
    return result;
}

std::string toUpper(const std::string& input) {
    std::string result = input;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return result;
}

std::string toLower(const std::string& input) {
    std::string result = input;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return result;
}

std::string camelToSnake(const std::string& input) {
    std::string result;
    for (std::size_t i = 0; i < input.length(); ++i) {
        if (i > 0 && std::isupper(static_cast<unsigned char>(input[i]))) {
            result += '_';
        }
        result += static_cast<char>(std::tolower(static_cast<unsigned char>(input[i])));
    }
    return result;
}

std::string escapeSql(const std::string& input) {
    std::string result;
    result.reserve(input.length());
    for (char c : input) {
        if (c == '\'') {
            result += "''";
        } else {
            result += c;
        }
    }
    return result;
}

} // namespace StringUtils

TemplateGenerator::TemplateGenerator(const ProjectConfig& config, const TemplateLoader& loader)
    : config_(config), loader_(loader) {
    if (config_.className.empty() && !config_.name.empty()) {
        config_.className = StringUtils::capitalize(config_.name);
    }
}

void TemplateGenerator::setConfig(const ProjectConfig& config) {
    config_ = config;
    if (config_.className.empty() && !config_.name.empty()) {
        config_.className = StringUtils::capitalize(config_.name);
    }
}

void TemplateGenerator::createDirectory(const std::string& path) {
    if (!fs::exists(path)) {
        fs::create_directories(path);
        std::cout << "Created directory: " << path << std::endl;
    }
}

void TemplateGenerator::writeFile(const std::string& filename, const std::string& content) {
    fs::path p(filename);
    if (p.has_parent_path() && !fs::exists(p.parent_path())) {
        fs::create_directories(p.parent_path());
    }
    std::ofstream file(filename, std::ios::binary);
    if (file.is_open()) {
        file << content;
        std::cout << "Generated: " << filename << std::endl;
    } else {
        std::cerr << "Error: Could not create " << filename << std::endl;
    }
}

std::string TemplateGenerator::buildDocComment() const {
    if (config_.description.empty()) {
        return "";
    }
    std::string comment = "/**\n * " + config_.description + "\n";
    if (!config_.author.empty()) {
        comment += " * @author " + config_.author + "\n";
    }
    if (!config_.version.empty()) {
        comment += " * @version " + config_.version + "\n";
    }
    comment += " */\n";
    return comment;
}

std::string TemplateGenerator::buildCMakeTargetBlock() const {
    std::string sources;
    if (config_.type == ProjectType::CONSOLE_APP ||
        config_.type == ProjectType::GUI_APP ||
        config_.type == ProjectType::UNIT_TEST) {
        sources = "    src/main.cpp\n    src/" + config_.name + ".cpp\n";
        if (config_.includeLikertScale) {
            sources += "    src/LikertScale.cpp\n";
        }
        return "# Executable\nadd_executable(" + config_.name + "\n" + sources + ")\n\n";
    }
    if (config_.type == ProjectType::STATIC_LIBRARY) {
        sources = "    src/" + config_.name + ".cpp\n";
        if (config_.includeLikertScale) {
            sources += "    src/LikertScale.cpp\n";
        }
        return "# Static Library\nadd_library(" + config_.name + " STATIC\n" + sources + ")\n\n";
    }
    if (config_.type == ProjectType::SHARED_LIBRARY) {
        sources = "    src/" + config_.name + ".cpp\n";
        if (config_.includeLikertScale) {
            sources += "    src/LikertScale.cpp\n";
        }
        return "# Shared Library\nadd_library(" + config_.name + " SHARED\n" + sources + ")\n\n";
    }
    return "";
}

std::string TemplateGenerator::buildCMakeTestsBlock() const {
    if (!config_.includeTests || config_.type == ProjectType::UNIT_TEST ||
        config_.type == ProjectType::SDD_TEST_SUITE) {
        return "";
    }
    return "# Unit Tests\n"
           "enable_testing()\n"
           "add_executable(" + config_.name + "_tests\n"
           "    tests/test_" + config_.name + ".cpp\n"
           ")\n"
           "add_test(NAME " + config_.name + "_tests COMMAND " + config_.name + "_tests)\n\n";
}

std::string TemplateGenerator::buildCMakeSddBlock() const {
    if (!config_.includeSddTests && config_.type != ProjectType::SDD_TEST_SUITE) {
        return "";
    }
    return "# SORREL SDD Tests\n"
           "enable_testing()\n"
           "add_executable(" + config_.name + "_sdd_tests\n"
           "    tests/sdd/sdd_runner.cpp\n"
           "    tests/sdd/fact_utils.cpp\n"
           "    tests/sdd/cards/" + config_.className + "Cards.cpp\n"
           ")\n"
           "target_include_directories(" + config_.name + "_sdd_tests PRIVATE tests/sdd include)\n"
           "add_test(\n"
           "    NAME " + config_.name + "_sdd_tests\n"
           "    COMMAND " + config_.name + "_sdd_tests ${CMAKE_SOURCE_DIR}/tests/sdd/facts/" + config_.name + ".facts\n"
           "    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}\n"
           ")\n\n";
}

std::string TemplateGenerator::buildCMakeFlagsBlock() const {
    if (config_.type == ProjectType::HEADER_ONLY || config_.type == ProjectType::SDD_TEST_SUITE) {
        return "";
    }
    return "# Compiler flags\n"
           "target_compile_options(" + config_.name + " PRIVATE\n"
           "    -Wall -Wextra -Wpedantic\n"
           ")\n\n"
           "# Installation\n"
           "install(TARGETS " + config_.name + " DESTINATION bin)\n"
           "install(FILES include/" + config_.name + ".h DESTINATION include)\n";
}

std::string TemplateGenerator::buildMakefileSddBlock() const {
    if (!config_.includeSddTests && config_.type != ProjectType::SDD_TEST_SUITE) {
        return "";
    }
    return "sdd_tests:\n"
           "\t$(MAKE) -C tests/sdd test\n\n";
}

std::map<std::string, std::string> TemplateGenerator::buildSubstitutions() const {
    return {
        {"{{project_name}}", config_.name},
        {"{{class_name}}", config_.className},
        {"{{class_name_lower}}", StringUtils::toLower(config_.className)},
        {"{{header_guard}}", StringUtils::toUpper(config_.name) + "_H"},
        {"{{description}}", config_.description},
        {"{{goal}}", config_.goal},
        {"{{author}}", config_.author},
        {"{{version}}", config_.version},
        {"{{doc_comment}}", buildDocComment()},
        {"{{cmake_target_block}}", buildCMakeTargetBlock()},
        {"{{cmake_tests_block}}", buildCMakeTestsBlock()},
        {"{{cmake_sdd_block}}", buildCMakeSddBlock()},
        {"{{cmake_flags_block}}", buildCMakeFlagsBlock()},
        {"{{makefile_sdd_block}}", buildMakefileSddBlock()},
    };
}

void TemplateGenerator::generateProject() {
    std::cout << "\n=== Generating Project Structure ===\n";

    createDirectory(config_.name);

    if (config_.type == ProjectType::SDD_TEST_SUITE) {
        generateSddTestConfiguration();
        if (config_.useCMake) {
            generateCMakeFile();
        }
        if (config_.includeGitIgnore) {
            generateGitIgnore();
        }
        generateReadme();
        generateLicense();
        std::cout << "\nSDD test project '" << config_.name << "' generated successfully!\n";
        return;
    }

    if (config_.type != ProjectType::HEADER_ONLY) {
        createDirectory(config_.name + "/src");
    }
    createDirectory(config_.name + "/include");

    if (config_.includeTests) {
        createDirectory(config_.name + "/tests");
    }

    if (config_.useCMake) {
        createDirectory(config_.name + "/build");
    }

    generateMainFile();
    generateHeaderFile();

    if (config_.type != ProjectType::HEADER_ONLY) {
        generateImplementationFile();
    }

    if (config_.useCMake) {
        generateCMakeFile();
    } else {
        generateMakefile();
    }

    if (config_.includeTests) {
        generateTestFile();
    }

    if (config_.includeSddTests) {
        generateSddTestConfiguration();
    }

    if (config_.includeGitIgnore) {
        generateGitIgnore();
    }

    const auto subs = buildSubstitutions();
    if (config_.includeLikertScale) {
        writeFile(config_.name + "/include/LikertScale.h",
                  loader_.getAndSubstitute("include/LikertScale.h", subs));
        writeFile(config_.name + "/src/LikertScale.cpp",
                  loader_.getAndSubstitute("src/LikertScale.cpp", subs));
    }

    if (config_.includeDataDictionary) {
        writeFile(config_.name + "/data_dictionary.md",
                  loader_.getAndSubstitute("data_dictionary.md", subs));
    }

    if (config_.includePrivacyPolicy) {
        writeFile(config_.name + "/PRIVACY_POLICY.md",
                  loader_.getAndSubstitute("PRIVACY_POLICY.md", subs));
    }

    generateReadme();
    generateLicense();

    std::cout << "\nProject '" << config_.name << "' generated successfully!\n";
    std::cout << "Navigate to the project directory: cd " << config_.name << std::endl;
}

void TemplateGenerator::generateSddTestConfiguration() {
    const auto subs = buildSubstitutions();
    const std::string sdd_root = config_.name + "/tests/sdd";

    createDirectory(sdd_root);
    createDirectory(sdd_root + "/cards");
    createDirectory(sdd_root + "/facts");
    createDirectory(sdd_root + "/selftest");

    writeFile(sdd_root + "/sdd.h", loader_.getAndSubstitute("sdd/sdd.h", subs));
    writeFile(sdd_root + "/fact_utils.h", loader_.getAndSubstitute("sdd/fact_utils.h", subs));
    writeFile(sdd_root + "/fact_utils.cpp", loader_.getAndSubstitute("sdd/fact_utils.cpp", subs));
    writeFile(sdd_root + "/sdd_runner.cpp", loader_.getAndSubstitute("sdd/sdd_runner.cpp", subs));
    writeFile(sdd_root + "/cards/" + config_.className + "Cards.cpp",
              loader_.getAndSubstitute("sdd/cards/project_cards.cpp", subs));
    writeFile(sdd_root + "/facts/" + config_.name + ".facts",
              loader_.getAndSubstitute("sdd/facts/project.facts", subs));
    writeFile(sdd_root + "/facts/environment.facts",
              loader_.getAndSubstitute("sdd/facts/environment.facts", subs));
    writeFile(sdd_root + "/facts/bypass.facts",
              loader_.getAndSubstitute("sdd/facts/bypass.facts", subs));
    writeFile(sdd_root + "/sorrel_checkins.md",
              loader_.getAndSubstitute("sdd/sorrel_checkins.md", subs));
    writeFile(sdd_root + "/sorrel_checkouts.md",
              loader_.getAndSubstitute("sdd/sorrel_checkouts.md", subs));
    writeFile(sdd_root + "/README.md", loader_.getAndSubstitute("sdd/README.md", subs));
    writeFile(sdd_root + "/Makefile", loader_.getAndSubstitute("sdd/Makefile", subs));
    writeFile(sdd_root + "/run_sdd_suite.sh", loader_.getAndSubstitute("sdd/run_sdd_suite.sh", subs));
    writeFile(sdd_root + "/run_sdd_suite.ps1", loader_.getAndSubstitute("sdd/run_sdd_suite.ps1", subs));
    writeFile(sdd_root + "/selftest/run_selftest.sh",
              loader_.getAndSubstitute("sdd/selftest/run_selftest.sh", subs));
    writeFile(sdd_root + "/selftest/run_selftest.ps1",
              loader_.getAndSubstitute("sdd/selftest/run_selftest.ps1", subs));
}

void TemplateGenerator::generateMainFile() {
    if (config_.type == ProjectType::STATIC_LIBRARY ||
        config_.type == ProjectType::SHARED_LIBRARY ||
        config_.type == ProjectType::HEADER_ONLY ||
        config_.type == ProjectType::SDD_TEST_SUITE) {
        return;
    }

    const auto subs = buildSubstitutions();
    std::string template_key = "src/main_console.cpp";
    switch (config_.type) {
        case ProjectType::CONSOLE_APP:
            template_key = config_.includeLikertScale
                ? "src/main_console_likert.cpp"
                : "src/main_console.cpp";
            break;
        case ProjectType::GUI_APP:
            template_key = "src/main_gui.cpp";
            break;
        case ProjectType::UNIT_TEST:
            template_key = "src/main_test.cpp";
            break;
        default:
            template_key = "src/main_console.cpp";
            break;
    }

    writeFile(config_.name + "/src/main.cpp", loader_.getAndSubstitute(template_key, subs));
}

void TemplateGenerator::generateHeaderFile() {
    const auto subs = buildSubstitutions();
    std::string template_key = "include/header_app.h";
    switch (config_.type) {
        case ProjectType::CONSOLE_APP:
        case ProjectType::GUI_APP:
            template_key = "include/header_app.h";
            break;
        case ProjectType::STATIC_LIBRARY:
        case ProjectType::SHARED_LIBRARY:
        case ProjectType::HEADER_ONLY:
            template_key = "include/header_library.h";
            break;
        case ProjectType::UNIT_TEST:
            template_key = "include/header_test.h";
            break;
        case ProjectType::SDD_TEST_SUITE:
            return;
    }
    writeFile(config_.name + "/include/" + config_.name + ".h",
              loader_.getAndSubstitute(template_key, subs));
}

void TemplateGenerator::generateImplementationFile() {
    const auto subs = buildSubstitutions();
    std::string template_key = "src/impl_app.cpp";
    switch (config_.type) {
        case ProjectType::CONSOLE_APP:
        case ProjectType::GUI_APP:
            template_key = "src/impl_app.cpp";
            break;
        case ProjectType::STATIC_LIBRARY:
        case ProjectType::SHARED_LIBRARY:
            template_key = "src/impl_library.cpp";
            break;
        case ProjectType::UNIT_TEST:
            template_key = "src/impl_test.cpp";
            break;
        case ProjectType::HEADER_ONLY:
        case ProjectType::SDD_TEST_SUITE:
            return;
    }
    writeFile(config_.name + "/src/" + config_.name + ".cpp",
              loader_.getAndSubstitute(template_key, subs));
}

void TemplateGenerator::generateCMakeFile() {
    writeFile(config_.name + "/CMakeLists.txt",
              loader_.getAndSubstitute("CMakeLists.txt", buildSubstitutions()));
}

void TemplateGenerator::generateMakefile() {
    writeFile(config_.name + "/Makefile",
              loader_.getAndSubstitute("Makefile", buildSubstitutions()));
}

void TemplateGenerator::generateTestFile() {
    if (config_.type == ProjectType::UNIT_TEST || config_.type == ProjectType::SDD_TEST_SUITE) {
        return;
    }
    writeFile(config_.name + "/tests/test_" + config_.name + ".cpp",
              loader_.getAndSubstitute("tests/test_unit.cpp", buildSubstitutions()));
}

void TemplateGenerator::generateGitIgnore() {
    writeFile(config_.name + "/.gitignore",
              loader_.getAndSubstitute(".gitignore", buildSubstitutions()));
}

void TemplateGenerator::generateLicense() {
    writeFile(config_.name + "/LICENSE",
              loader_.getAndSubstitute("LICENSE", buildSubstitutions()));
}

void TemplateGenerator::generateReadme() {
    writeFile(config_.name + "/README.md",
              loader_.getAndSubstitute("README.md", buildSubstitutions()));
}
