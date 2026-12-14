#include "test_framework.h"
#include "TemplateGenerator.h"
#include "TemplateLoader.h"

#include <filesystem>
#include <fstream>
#include <memory>

namespace fs = std::filesystem;

namespace TestHelpers {

void cleanupTestDirectory(const std::string& dir) {
    if (fs::exists(dir)) {
        std::error_code ec;
        fs::remove_all(dir, ec);
    }
}

const std::string& testDbDir() {
    static const std::string dir = (fs::temp_directory_path() / "memora_unit_test_tissdb").string();
    return dir;
}

TemplateLoader& sharedLoader() {
    static std::unique_ptr<TemplateLoader> instance;
    if (!instance) {
        cleanupTestDirectory(testDbDir());
        instance = std::make_unique<TemplateLoader>("SQL/templates.sql", testDbDir(), true);
    }
    return *instance;
}

ProjectConfig createTestConfig(const std::string& name = "test_project") {
    ProjectConfig config;
    config.name = name;
    config.className = StringUtils::capitalize(name);
    config.description = "Test project for unit testing";
    config.goal = "Test the template generator functionality";
    config.author = "Test Author";
    config.version = "1.0.0";
    config.type = ProjectType::CONSOLE_APP;
    config.useCMake = true;
    config.includeTests = true;
    config.includeSddTests = false;
    config.includeGitIgnore = true;
    return config;
}

} // namespace TestHelpers

using namespace TestFramework;

SETUP() {
    (void)TestHelpers::sharedLoader();
}

TEARDOWN() {
    TestHelpers::cleanupTestDirectory("test_project");
    TestHelpers::cleanupTestDirectory("test_library");
    TestHelpers::cleanupTestDirectory("test_gui");
}

// Helper function tests
TEST(capitalize_function, "Helper Functions") {
    SCENARIO("Testing string capitalization");
    GIVEN("a lowercase string");
    std::string input = "hello";

    WHEN("capitalize function is called");
    std::string result = StringUtils::capitalize(input);

    THEN("first character should be uppercase");
    ASSERT_EQ("Hello", result);
}

TEST(toUpper_function, "Helper Functions") {
    std::string input = "hello world";
    std::string result = StringUtils::toUpper(input);
    ASSERT_EQ("HELLO WORLD", result);
}

TEST(toLower_function, "Helper Functions") {
    std::string input = "HELLO WORLD";
    std::string result = StringUtils::toLower(input);
    ASSERT_EQ("hello world", result);
}

TEST(camelToSnake_function, "Helper Functions") {
    SCENARIO("Converting camelCase to snake_case");
    GIVEN("a camelCase string");
    std::string input = "myTestProject";

    WHEN("camelToSnake function is called");
    std::string result = StringUtils::camelToSnake(input);

    THEN("result should be in snake_case");
    ASSERT_EQ("my_test_project", result);
}

// TissDB template loading tests
TEST(tissdb_loader_populates_templates, "TissDB Integration") {
    SCENARIO("Loading SQL/templates.sql into embedded TissDB");
    GIVEN("a TemplateLoader backed by TissDB");
    TemplateLoader& loader = TestHelpers::sharedLoader();

    WHEN("stored templates are queried");
    THEN("core and SDD templates should be present");
    ASSERT_TRUE(loader.store().hasTable("templates"));
    ASSERT_TRUE(loader.templateCount() >= 36);
    ASSERT_TRUE(loader.hasTemplate("LICENSE"));
    ASSERT_TRUE(loader.hasTemplate("README.md"));
    ASSERT_TRUE(loader.hasTemplate("sdd/sdd.h"));
    ASSERT_TRUE(loader.hasTemplate("sdd/sdd_runner.cpp"));
    ASSERT_TRUE(loader.hasTemplate("sdd/run_sdd_suite.sh"));
    ASSERT_TRUE(loader.hasTemplate("sdd/run_sdd_suite.ps1"));
    ASSERT_TRUE(loader.listTemplatesByCategory("sdd").size() >= 16);
}

// Template generator core functionality tests
TEST(template_generator_creation, "Core Functionality") {
    SCENARIO("Creating a TemplateGenerator instance");
    GIVEN("a ProjectConfig and TissDB-backed TemplateLoader");
    ProjectConfig config = TestHelpers::createTestConfig();

    WHEN("TemplateGenerator is instantiated");
    TemplateGenerator generator(config, TestHelpers::sharedLoader());

    THEN("instance should be created successfully");
    ASSERT_EQ("test_project", generator.getConfig().name);
}

TEST(project_config_setting, "Core Functionality") {
    SCENARIO("Setting project configuration");
    GIVEN("a TemplateGenerator and ProjectConfig");
    ProjectConfig config = TestHelpers::createTestConfig();
    TemplateGenerator generator(config, TestHelpers::sharedLoader());

    WHEN("setConfig is called");
    ProjectConfig updated = TestHelpers::createTestConfig("updated_project");
    ASSERT_NO_THROW([&]() { generator.setConfig(updated); });

    THEN("configuration should be updated without errors");
    ASSERT_EQ("updated_project", generator.getConfig().name);
}

// File generation tests
TEST(console_app_generation, "Project Generation") {
    SCENARIO("Generating a console application project");
    GIVEN("a configured TemplateGenerator for console app");
    ProjectConfig config = TestHelpers::createTestConfig("test_console");
    config.type = ProjectType::CONSOLE_APP;
    TemplateGenerator generator(config, TestHelpers::sharedLoader());

    WHEN("generateProject is called");
    ASSERT_NO_THROW([&]() { generator.generateProject(); });

    THEN("project directory and files should be created");
    ASSERT_DIR_EXISTS("test_console");
    ASSERT_DIR_EXISTS("test_console/src");
    ASSERT_DIR_EXISTS("test_console/include");
    ASSERT_DIR_EXISTS("test_console/tests");
    ASSERT_FILE_EXISTS("test_console/src/main.cpp");
    ASSERT_FILE_EXISTS("test_console/include/test_console.h");
    ASSERT_FILE_EXISTS("test_console/src/test_console.cpp");
    ASSERT_FILE_EXISTS("test_console/CMakeLists.txt");
    ASSERT_FILE_EXISTS("test_console/README.md");
    ASSERT_FILE_EXISTS("test_console/LICENSE");
    ASSERT_FILE_EXISTS("test_console/.gitignore");

    TestHelpers::cleanupTestDirectory("test_console");
}

TEST(static_library_generation, "Project Generation") {
    SCENARIO("Generating a static library project");
    GIVEN("a configured TemplateGenerator for static library");
    ProjectConfig config = TestHelpers::createTestConfig("test_lib");
    config.type = ProjectType::STATIC_LIBRARY;
    TemplateGenerator generator(config, TestHelpers::sharedLoader());

    WHEN("generateProject is called");
    ASSERT_NO_THROW([&]() { generator.generateProject(); });

    THEN("library project should be created without main.cpp");
    ASSERT_DIR_EXISTS("test_lib");
    ASSERT_DIR_EXISTS("test_lib/src");
    ASSERT_DIR_EXISTS("test_lib/include");
    ASSERT_FILE_EXISTS("test_lib/include/test_lib.h");
    ASSERT_FILE_EXISTS("test_lib/src/test_lib.cpp");
    ASSERT_FILE_EXISTS("test_lib/CMakeLists.txt");
    ASSERT_FALSE(fs::exists("test_lib/src/main.cpp"));

    TestHelpers::cleanupTestDirectory("test_lib");
}

TEST(header_only_library_generation, "Project Generation") {
    SCENARIO("Generating a header-only library project");
    GIVEN("a configured TemplateGenerator for header-only library");
    ProjectConfig config = TestHelpers::createTestConfig("test_header_lib");
    config.type = ProjectType::HEADER_ONLY;
    TemplateGenerator generator(config, TestHelpers::sharedLoader());

    WHEN("generateProject is called");
    ASSERT_NO_THROW([&]() { generator.generateProject(); });

    THEN("header-only project should be created without src directory");
    ASSERT_DIR_EXISTS("test_header_lib");
    ASSERT_DIR_EXISTS("test_header_lib/include");
    ASSERT_FILE_EXISTS("test_header_lib/include/test_header_lib.h");
    ASSERT_FALSE(fs::exists("test_header_lib/src"));

    TestHelpers::cleanupTestDirectory("test_header_lib");
}

TEST(sdd_configuration_generation, "SDD Template Generation") {
    SCENARIO("Generating a project with SORREL SDD test configuration");
    GIVEN("a configured TemplateGenerator with includeSddTests enabled");
    ProjectConfig config = TestHelpers::createTestConfig("test_sdd_proj");
    config.includeSddTests = true;
    TemplateGenerator generator(config, TestHelpers::sharedLoader());

    WHEN("generateProject is called");
    ASSERT_NO_THROW([&]() { generator.generateProject(); });

    THEN("all SORREL SDD files and CMake target should be created");
    ASSERT_DIR_EXISTS("test_sdd_proj/tests/sdd");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/sdd.h");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/fact_utils.h");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/fact_utils.cpp");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/sdd_runner.cpp");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/cards/Test_sdd_projCards.cpp");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/facts/test_sdd_proj.facts");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/facts/bypass.facts");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/sorrel_checkins.md");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/sorrel_checkouts.md");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/run_sdd_suite.sh");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/run_sdd_suite.ps1");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/selftest/run_selftest.sh");
    ASSERT_FILE_EXISTS("test_sdd_proj/tests/sdd/selftest/run_selftest.ps1");
    ASSERT_FILE_CONTAINS("test_sdd_proj/CMakeLists.txt", "test_sdd_proj_sdd_tests");

    TestHelpers::cleanupTestDirectory("test_sdd_proj");
}

// File content validation tests
TEST(main_cpp_content_validation, "Content Validation") {
    SCENARIO("Validating main.cpp content for console app");
    GIVEN("a generated console application");
    ProjectConfig config = TestHelpers::createTestConfig("content_test");
    config.type = ProjectType::CONSOLE_APP;
    TemplateGenerator generator(config, TestHelpers::sharedLoader());
    generator.generateProject();

    WHEN("main.cpp is examined");
    THEN("it should contain expected content");
    ASSERT_FILE_CONTAINS("content_test/src/main.cpp", "#include <iostream>");
    ASSERT_FILE_CONTAINS("content_test/src/main.cpp", "#include \"../include/content_test.h\"");
    ASSERT_FILE_CONTAINS("content_test/src/main.cpp", "int main()");
    ASSERT_FILE_CONTAINS("content_test/src/main.cpp", "Content_test app;");
    ASSERT_FILE_CONTAINS("content_test/src/main.cpp", "return app.run();");

    TestHelpers::cleanupTestDirectory("content_test");
}

TEST(header_file_content_validation, "Content Validation") {
    SCENARIO("Validating header file content");
    GIVEN("a generated project");
    ProjectConfig config = TestHelpers::createTestConfig("header_test");
    TemplateGenerator generator(config, TestHelpers::sharedLoader());
    generator.generateProject();

    WHEN("header file is examined");
    THEN("it should contain proper header guards and class definition");
    ASSERT_FILE_CONTAINS("header_test/include/header_test.h", "#ifndef HEADER_TEST_H");
    ASSERT_FILE_CONTAINS("header_test/include/header_test.h", "#define HEADER_TEST_H");
    ASSERT_FILE_CONTAINS("header_test/include/header_test.h", "class Header_test");
    ASSERT_FILE_CONTAINS("header_test/include/header_test.h", "public:");
    ASSERT_FILE_CONTAINS("header_test/include/header_test.h", "private:");
    ASSERT_FILE_CONTAINS("header_test/include/header_test.h", "#endif // HEADER_TEST_H");

    TestHelpers::cleanupTestDirectory("header_test");
}

TEST(cmake_file_content_validation, "Content Validation") {
    SCENARIO("Validating CMakeLists.txt content");
    GIVEN("a generated project with CMake enabled");
    ProjectConfig config = TestHelpers::createTestConfig("cmake_test");
    config.useCMake = true;
    TemplateGenerator generator(config, TestHelpers::sharedLoader());
    generator.generateProject();

    WHEN("CMakeLists.txt is examined");
    THEN("it should contain proper CMake configuration");
    ASSERT_FILE_CONTAINS("cmake_test/CMakeLists.txt", "cmake_minimum_required(VERSION 3.12)");
    ASSERT_FILE_CONTAINS("cmake_test/CMakeLists.txt", "project(cmake_test VERSION 1.0.0)");
    ASSERT_FILE_CONTAINS("cmake_test/CMakeLists.txt", "set(CMAKE_CXX_STANDARD 17)");
    ASSERT_FILE_CONTAINS("cmake_test/CMakeLists.txt", "add_executable(cmake_test");

    TestHelpers::cleanupTestDirectory("cmake_test");
}

TEST(readme_content_validation, "Content Validation") {
    SCENARIO("Validating README.md content");
    GIVEN("a generated project");
    ProjectConfig config = TestHelpers::createTestConfig("readme_test");
    config.description = "A test project for README validation";
    config.goal = "Test README generation";
    config.author = "Test Author";
    TemplateGenerator generator(config, TestHelpers::sharedLoader());
    generator.generateProject();

    WHEN("README.md is examined");
    THEN("it should contain project information");
    ASSERT_FILE_CONTAINS("readme_test/README.md", "# Readme_test");
    ASSERT_FILE_CONTAINS("readme_test/README.md", "## Description");
    ASSERT_FILE_CONTAINS("readme_test/README.md", "A test project for README validation");
    ASSERT_FILE_CONTAINS("readme_test/README.md", "## Goal");
    ASSERT_FILE_CONTAINS("readme_test/README.md", "Test README generation");
    ASSERT_FILE_CONTAINS("readme_test/README.md", "## Author");
    ASSERT_FILE_CONTAINS("readme_test/README.md", "Test Author");

    TestHelpers::cleanupTestDirectory("readme_test");
}

// Build system tests
TEST(makefile_generation, "Build Systems") {
    SCENARIO("Generating Makefile instead of CMake");
    GIVEN("a project configured to use Makefile");
    ProjectConfig config = TestHelpers::createTestConfig("makefile_test");
    config.useCMake = false;
    TemplateGenerator generator(config, TestHelpers::sharedLoader());

    WHEN("generateProject is called");
    generator.generateProject();

    THEN("Makefile should be created instead of CMakeLists.txt");
    ASSERT_FILE_EXISTS("makefile_test/Makefile");
    ASSERT_FALSE(fs::exists("makefile_test/CMakeLists.txt"));
    ASSERT_FILE_CONTAINS("makefile_test/Makefile", "CXX = g++");
    ASSERT_FILE_CONTAINS("makefile_test/Makefile", "CXXFLAGS = -std=c++17");

    TestHelpers::cleanupTestDirectory("makefile_test");
}

// Integration tests
TEST(full_workflow_integration, "Integration") {
    SCENARIO("Complete workflow from config to build-ready project");
    GIVEN("a complete project configuration");
    ProjectConfig config = TestHelpers::createTestConfig("integration_test");
    config.description = "Full integration test project";
    config.goal = "Test complete workflow";
    config.author = "Integration Tester";
    config.version = "2.0.0";
    config.type = ProjectType::CONSOLE_APP;
    config.useCMake = true;
    config.includeTests = true;
    config.includeSddTests = true;
    config.includeGitIgnore = true;
    TemplateGenerator generator(config, TestHelpers::sharedLoader());

    WHEN("complete project generation workflow is executed");
    ASSERT_NO_THROW([&]() { generator.generateProject(); });

    THEN("all expected files should be present and valid");
    ASSERT_DIR_EXISTS("integration_test");
    ASSERT_DIR_EXISTS("integration_test/src");
    ASSERT_DIR_EXISTS("integration_test/include");
    ASSERT_DIR_EXISTS("integration_test/tests");
    ASSERT_DIR_EXISTS("integration_test/tests/sdd");
    ASSERT_FILE_EXISTS("integration_test/src/main.cpp");
    ASSERT_FILE_EXISTS("integration_test/include/integration_test.h");
    ASSERT_FILE_EXISTS("integration_test/src/integration_test.cpp");
    ASSERT_FILE_EXISTS("integration_test/CMakeLists.txt");
    ASSERT_FILE_EXISTS("integration_test/README.md");
    ASSERT_FILE_EXISTS("integration_test/LICENSE");
    ASSERT_FILE_EXISTS("integration_test/.gitignore");
    ASSERT_FILE_EXISTS("integration_test/tests/test_integration_test.cpp");
    ASSERT_FILE_CONTAINS("integration_test/README.md", "Full integration test project");
    ASSERT_FILE_CONTAINS("integration_test/README.md", "Test complete workflow");
    ASSERT_FILE_CONTAINS("integration_test/README.md", "Integration Tester");
    ASSERT_FILE_CONTAINS("integration_test/README.md", "2.0.0");

    TestHelpers::cleanupTestDirectory("integration_test");
}

int main() {
    std::cout << "=== Template Generator Test Suite (TissDB-backed) ===" << std::endl;
    std::cout << "Running comprehensive tests for the C++ Template Generator\n" << std::endl;

    TestFramework::getGlobalRunner().runAllTests();

    int failed = TestFramework::getGlobalRunner().getFailedCount();
    TestHelpers::cleanupTestDirectory(TestHelpers::testDbDir());

    if (failed == 0) {
        std::cout << "\nAll unit tests passed! Template Generator is working correctly." << std::endl;
    } else {
        std::cout << "\n" << failed << " test(s) failed. Please review the failures above." << std::endl;
    }

    return failed;
}
