-- =================================================================
-- TissDB Schema for Quanta Memora Project & SDD Templates
-- Compatible with TissQL (Quanta Tissu / TissDB)
-- =================================================================

DROP TABLE IF EXISTS templates;

CREATE TABLE IF NOT EXISTS templates (
    template_key TEXT NOT NULL UNIQUE,
    project_name TEXT NOT NULL,
    file_path TEXT NOT NULL,
    category TEXT NOT NULL,
    description TEXT,
    content TEXT NOT NULL
);

CREATE INDEX IF NOT EXISTS idx_templates_key ON templates(template_key);
CREATE INDEX IF NOT EXISTS idx_templates_project ON templates(project_name);
CREATE INDEX IF NOT EXISTS idx_templates_category ON templates(category);

-- =================================================================
-- Quanta Memora Project & SORREL SDD Templates Data (TissQL)
-- Total templates: 36
-- =================================================================

-- Template: LICENSE (docs)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'LICENSE',
    'LICENSE',
    'generic',
    'LICENSE',
    'docs',
    'MIT License template',
    'MIT License

Copyright (c) 2024 {{author}}

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
'
);

-- Template: README.md (docs)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'README.md',
    'README.md',
    'generic',
    'README.md',
    'docs',
    'Project README documentation template',
    '# {{class_name}}

## Description
{{description}}

## Goal
{{goal}}

## Version
{{version}}

## Building

### Using CMake
```bash
cmake -S . -B build
cmake --build build
```

### Using Makefile
```bash
make
```

## Author
{{author}}
'
);

-- Template: .gitignore (vcs)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    '.gitignore',
    '.gitignore',
    'generic',
    '.gitignore',
    'vcs',
    'Standard C++ project .gitignore template',
    '# Compiled Object files
*.slo
*.lo
*.o
*.obj

# Precompiled Headers
*.gch
*.pch

# Compiled Dynamic libraries
*.so
*.dylib
*.dll

# Fortran module files
*.mod
*.smod

# Compiled Static libraries
*.lai
*.la
*.a
*.lib

# Executables
*.exe
*.out
*.app

# Build directories
build/
obj/
bin/

# IDE files
.vscode/
.vs/
*.vcxproj*
*.sln

# CMake
CMakeCache.txt
CMakeFiles/
cmake_install.cmake
Makefile

# Debug files
*.dSYM/
*.su
*.idb
*.pdb

# Project specific
{{project_name}}
{{project_name}}_tests
{{project_name}}_sdd_tests
'
);

-- Template: src/main_console.cpp (source)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'src/main_console.cpp',
    'src/main_console.cpp',
    'console_app',
    'src/main.cpp',
    'source',
    'Console application main.cpp template',
    '#include <iostream>
#include "../include/{{project_name}}.h"

int main() {
    std::cout << "Launching {{class_name}} Application..." << std::endl;

    {{class_name}} app;
    return app.run();
}
'
);

-- Template: src/main_console_likert.cpp (source)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'src/main_console_likert.cpp',
    'src/main_console_likert.cpp',
    'console_app',
    'src/main.cpp',
    'source',
    'Console application main.cpp with LikertScale module',
    '#include <iostream>
#include "../include/{{project_name}}.h"
#include "../include/LikertScale.h"
#include <vector>

int main() {
    std::cout << "Launching {{class_name}} Application..." << std::endl;

    // Example usage of LikertScale
    std::vector<std::string> options = {
        "Strongly Disagree",
        "Disagree",
        "Neutral",
        "Agree",
        "Strongly Agree"
    };
    LikertScale scale("The software was easy to use.", options);
    int response = scale.displayAndGetResponse();
    std::cout << "\nYou selected option: " << response << " - " << options[response - 1] << std::endl;

    {{class_name}} app;
    return app.run();
}
'
);

-- Template: src/main_gui.cpp (source)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'src/main_gui.cpp',
    'src/main_gui.cpp',
    'gui_app',
    'src/main.cpp',
    'source',
    'GUI application main.cpp template',
    '#include <iostream>
#include "../include/{{project_name}}.h"

// TODO: Include GUI framework headers (Qt, GTK, etc.)

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    std::cout << "Launching {{class_name}} GUI Application..." << std::endl;

    // TODO: Initialize GUI framework
    {{class_name}} app;
    return app.run();
}
'
);

-- Template: src/main_test.cpp (source)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'src/main_test.cpp',
    'src/main_test.cpp',
    'unit_test',
    'src/main.cpp',
    'source',
    'Unit test runner main.cpp template',
    '#include <iostream>
#include "../include/{{project_name}}.h"

// Simple test runner - consider using Google Test, Catch2, or SORREL SDD
int main() {
    std::cout << "Running {{class_name}} Tests..." << std::endl;

    {{class_name}}Test test;
    return test.runAllTests();
}
'
);

-- Template: include/header_app.h (header)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'include/header_app.h',
    'include/header_app.h',
    'app',
    'include/{{project_name}}.h',
    'header',
    'Application class header template',
    '#ifndef {{header_guard}}
#define {{header_guard}}

#include <string>
#include <vector>
#include <memory>

{{doc_comment}}class {{class_name}} {
private:
    std::string appName;
    bool isRunning;

public:
    {{class_name}}();
    ~{{class_name}}();

    int run();
    void shutdown();

    // Core functionality
    void initialize();
    void update();
    void cleanup();
    std::string getVersion() const;
};

#endif // {{header_guard}}
'
);

-- Template: include/header_library.h (header)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'include/header_library.h',
    'include/header_library.h',
    'library',
    'include/{{project_name}}.h',
    'header',
    'Library class header template',
    '#ifndef {{header_guard}}
#define {{header_guard}}

#include <string>
#include <vector>
#include <memory>

{{doc_comment}}class {{class_name}} {
private:
    // Private members

public:
    {{class_name}}();
    ~{{class_name}}();

    // Public API
    void process();
    std::string getVersion() const;
};

// Utility functions
namespace {{class_name_lower}}_utils {
    void helperFunction();
}

#endif // {{header_guard}}
'
);

-- Template: include/header_test.h (header)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'include/header_test.h',
    'include/header_test.h',
    'unit_test',
    'include/{{project_name}}.h',
    'header',
    'Unit test class header template',
    '#ifndef {{header_guard}}
#define {{header_guard}}

#include <string>
#include <vector>
#include <memory>

{{doc_comment}}class {{class_name}}Test {
private:
    int passedTests;
    int failedTests;

    void assertCondition(bool condition, const std::string& testName);

public:
    {{class_name}}Test();
    ~{{class_name}}Test();

    int runAllTests();
    void testBasicFunctionality();
    void testEdgeCases();
    void printResults();
};

#endif // {{header_guard}}
'
);

-- Template: src/impl_app.cpp (source)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'src/impl_app.cpp',
    'src/impl_app.cpp',
    'app',
    'src/{{project_name}}.cpp',
    'source',
    'Application class implementation template',
    '#include "../include/{{project_name}}.h"
#include <iostream>
#include <stdexcept>

{{class_name}}::{{class_name}}()
    : appName("{{class_name}}"), isRunning(false) {
    // Constructor implementation
}

{{class_name}}::~{{class_name}}() {
    cleanup();
}

int {{class_name}}::run() {
    try {
        initialize();
        isRunning = true;

        std::cout << "Running {{description}}..." << std::endl;

        // Main application loop
        while (isRunning) {
            update();
            // TODO: Implement main logic: {{goal}}
            break; // Remove this for continuous running
        }

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}

void {{class_name}}::initialize() {
    std::cout << "Initializing " << appName << "..." << std::endl;
    // TODO: Add initialization logic
}

void {{class_name}}::update() {
    // TODO: Add update logic
}

void {{class_name}}::cleanup() {
    std::cout << "Cleaning up " << appName << "..." << std::endl;
    // TODO: Add cleanup logic
}

void {{class_name}}::shutdown() {
    isRunning = false;
}

std::string {{class_name}}::getVersion() const {
    return "{{version}}";
}
'
);

-- Template: src/impl_library.cpp (source)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'src/impl_library.cpp',
    'src/impl_library.cpp',
    'library',
    'src/{{project_name}}.cpp',
    'source',
    'Library class implementation template',
    '#include "../include/{{project_name}}.h"
#include <iostream>
#include <stdexcept>

{{class_name}}::{{class_name}}() {
    // Constructor implementation
}

{{class_name}}::~{{class_name}}() {
    // Destructor implementation
}

void {{class_name}}::process() {
    std::cout << "Processing with {{class_name}}..." << std::endl;
    // TODO: Implement core functionality: {{goal}}
}

std::string {{class_name}}::getVersion() const {
    return "{{version}}";
}

// Utility functions implementation
namespace {{class_name_lower}}_utils {
    void helperFunction() {
        // TODO: Implement helper functionality
    }
}
'
);

-- Template: src/impl_test.cpp (source)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'src/impl_test.cpp',
    'src/impl_test.cpp',
    'unit_test',
    'src/{{project_name}}.cpp',
    'source',
    'Unit test class implementation template',
    '#include "../include/{{project_name}}.h"
#include <iostream>
#include <stdexcept>

{{class_name}}Test::{{class_name}}Test()
    : passedTests(0), failedTests(0) {
    // Test constructor
}

{{class_name}}Test::~{{class_name}}Test() {
    // Test destructor
}

int {{class_name}}Test::runAllTests() {
    std::cout << "Running all tests for {{class_name}}..." << std::endl;

    testBasicFunctionality();
    testEdgeCases();

    printResults();
    return (failedTests == 0) ? 0 : 1;
}

void {{class_name}}Test::testBasicFunctionality() {
    // TODO: Implement basic functionality tests
    assertCondition(true, "Basic functionality test");
}

void {{class_name}}Test::testEdgeCases() {
    // TODO: Implement edge case tests
    assertCondition(true, "Edge cases test");
}

void {{class_name}}Test::assertCondition(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << std::endl;
        passedTests++;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
        failedTests++;
    }
}

void {{class_name}}Test::printResults() {
    std::cout << "\nTest Results:" << std::endl;
    std::cout << "Passed: " << passedTests << std::endl;
    std::cout << "Failed: " << failedTests << std::endl;
    std::cout << "Total: " << (passedTests + failedTests) << std::endl;
}
'
);

-- Template: CMakeLists.txt (build)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'CMakeLists.txt',
    'CMakeLists.txt',
    'build',
    'CMakeLists.txt',
    'build',
    'CMakeLists.txt project build configuration template',
    'cmake_minimum_required(VERSION 3.12)
project({{project_name}} VERSION {{version}})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

{{cmake_target_block}}{{cmake_tests_block}}{{cmake_sdd_block}}{{cmake_flags_block}}'
);

-- Template: Makefile (build)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'Makefile',
    'Makefile',
    'build',
    'Makefile',
    'build',
    'Cross-platform GNU Makefile project build configuration template (Windows & Linux)',
    '# Cross-platform Makefile for {{project_name}} (Linux, macOS, Windows MinGW)

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
SRCDIR = src
OBJDIR = obj
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)

ifeq ($(OS),Windows_NT)
  EXT = .exe
  MKDIR_OBJ = if not exist $(OBJDIR) mkdir $(OBJDIR)
  RM_CMD = del /Q /F
  RM_DIR = if exist $(OBJDIR) rmdir /S /Q $(OBJDIR)
else
  EXT =
  MKDIR_OBJ = mkdir -p $(OBJDIR)
  RM_CMD = rm -f
  RM_DIR = rm -rf $(OBJDIR)
endif

TARGET = {{project_name}}$(EXT)

.PHONY: all clean debug release sdd_tests

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR):
	$(MKDIR_OBJ)

debug: CXXFLAGS += -g -DDEBUG
debug: $(TARGET)

release: CXXFLAGS += -O3 -DNDEBUG
release: $(TARGET)

{{makefile_sdd_block}}clean:
	$(RM_DIR)
	$(RM_CMD) $(TARGET) run_sdd_tests$(EXT) 2>/dev/null || true

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/
'
);

-- Template: tests/test_unit.cpp (test)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'tests/test_unit.cpp',
    'tests/test_unit.cpp',
    'testing',
    'tests/test_{{project_name}}.cpp',
    'test',
    'Unit test file template',
    '#include "../include/{{project_name}}.h"
#include <iostream>
#include <cassert>

// Simple test framework - consider using Google Test, Catch2, or SORREL SDD

void test_{{class_name_lower}}_creation() {
    {{class_name}} obj;
    (void)obj;
    std::cout << "[PASS] {{class_name}} creation test" << std::endl;
}

void test_{{class_name_lower}}_functionality() {
    {{class_name}} obj;
    (void)obj;
    // TODO: Add specific functionality tests
    std::cout << "[PASS] {{class_name}} functionality test" << std::endl;
}

int main() {
    std::cout << "Running tests for {{class_name}}..." << std::endl;

    test_{{class_name_lower}}_creation();
    test_{{class_name_lower}}_functionality();

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
'
);

-- Template: include/LikertScale.h (module)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'include/LikertScale.h',
    'include/LikertScale.h',
    'cbt',
    'include/LikertScale.h',
    'module',
    'Likert scale header template for mental health and survey apps',
    '#ifndef LIKERT_SCALE_H
#define LIKERT_SCALE_H

#include <string>
#include <vector>

/**
 * @class LikertScale
 * @brief A simple class to display a Likert scale question and get a response.
 */
class LikertScale {
public:
    LikertScale(const std::string& question, const std::vector<std::string>& options);
    int displayAndGetResponse();

private:
    std::string question_;
    std::vector<std::string> options_;
};

#endif // LIKERT_SCALE_H
'
);

-- Template: src/LikertScale.cpp (module)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'src/LikertScale.cpp',
    'src/LikertScale.cpp',
    'cbt',
    'src/LikertScale.cpp',
    'module',
    'Likert scale implementation template',
    '#include "../include/LikertScale.h"
#include <iostream>
#include <limits>

LikertScale::LikertScale(const std::string& question, const std::vector<std::string>& options)
    : question_(question), options_(options) {}

int LikertScale::displayAndGetResponse() {
    std::cout << "\n" << question_ << std::endl;
    for (size_t i = 0; i < options_.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << options_[i] << std::endl;
    }

    int response = 0;
    while (true) {
        std::cout << "Enter your choice (1-" << options_.size() << "): ";
        std::cin >> response;

        if (std::cin.good() && response >= 1 && response <= static_cast<int>(options_.size())) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), ''\n'');
            return response;
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), ''\n'');
            std::cout << "Invalid input. Please enter a number between 1 and " << options_.size() << "." << std::endl;
        }
    }
}
'
);

-- Template: data_dictionary.md (docs)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'data_dictionary.md',
    'data_dictionary.md',
    'research',
    'data_dictionary.md',
    'docs',
    'Research data dictionary template',
    '# Data Dictionary for {{project_name}}

This document describes the format of the data files generated by this application.

## File Naming Convention

Data files are named using the following convention:
`<participant_id>_<session_id>_<timestamp>.csv`

## Data Columns

| Column Name      | Data Type | Description                                        |
|------------------|-----------|----------------------------------------------------|
| `participant_id` | string    | Unique identifier for the participant.             |
| `timestamp`      | string    | ISO 8601 timestamp of the event.                   |
| `event_type`     | string    | The type of event being logged (e.g., ''response''). |
| `event_data`     | JSON      | A JSON object containing event-specific data.      |

---
*This is a template. Please update it to reflect the actual data your application will generate.*
'
);

-- Template: PRIVACY_POLICY.md (docs)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'PRIVACY_POLICY.md',
    'PRIVACY_POLICY.md',
    'research',
    'PRIVACY_POLICY.md',
    'docs',
    'Research application privacy policy template',
    '# Privacy Policy for {{project_name}}

**Last Updated:** [Date]

This privacy policy explains how {{author}} collects, uses, and protects your data in relation to the {{project_name}} application.

## 1. Data We Collect

This application collects the following data:
- **[List of data collected, e.g., survey responses, reaction times, etc.]**
- **[Specify if any personally identifiable information (PII) is collected]**

## 2. How We Use Your Data

Your data is used for the following research purposes:
- **[Primary research goal, e.g., To study the effects of X on Y]**
- **[Secondary research goals]**

## 3. Data Storage and Security

All data is stored locally on your device in the following location: `[Specify data storage path]`. We take reasonable measures to protect your data, including **[mention any security measures like encryption, if applicable]**.

## 4. Data Sharing

We will not share your personally identifiable data with third parties without your explicit consent. Anonymized, aggregated data may be shared with the broader scientific community or published in academic journals.

## 5. Your Rights

You have the right to:
- Access your data at any time.
- Request the deletion of your data.
- Withdraw from the study at any time without penalty.

## 6. Contact Us

If you have any questions about this privacy policy, please contact us at **[Your Contact Email or Information]**.
'
);

-- Template: sdd/sdd.h (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/sdd.h',
    'sdd/sdd.h',
    'sdd_tests',
    'tests/sdd/sdd.h',
    'sdd',
    'SORREL SDD Context and SDD_CARD macro header',
    '#ifndef SDD_H
#define SDD_H

// Specification-by-data tests (SORREL SDD, aligned with quanta_lista and quanta_glia).
// A card evaluates a scenario from a .facts file: it reads what is given, does the work,
// and reports what actually happened. Only the facts file says what is right, so a card
// holds no expected values, and it cannot pass by doing nothing: a fact it never reads or
// an expectation it never reports is a failure.

#include "fact_utils.h"

#include <cstddef>
#include <functional>
#include <set>
#include <string>
#include <vector>

namespace Sorrel {
namespace Sdd {

class Context {
public:
    Context(const Util::Scenario& scenario, int report_fd, std::string stdout_path, std::string report_path = "")
        : scenario_(scenario),
          report_fd_(report_fd),
          stdout_path_(std::move(stdout_path)),
          report_path_(std::move(report_path)) {}

    // A fact from the file. Asking for one that is not there fails the scenario.
    std::string given(const std::string& key);

    // Reports what actually happened, to compare with the file''s expectation of this key.
    void actual(const std::string& key, const std::string& value);
    void actual(const std::string& key, bool value) { actual(key, std::string(value ? "yes" : "no")); }
    void actual(const std::string& key, const char* value) { actual(key, std::string(value)); }
    void actual(const std::string& key, long long value) { actual(key, std::to_string(value)); }
    void actual(const std::string& key, int value) { actual(key, std::to_string(value)); }
    void actual(const std::string& key, size_t value) { actual(key, std::to_string(value)); }

    // Everything written to standard output since the last call.
    std::string newOutput();

    // Reports unused facts and unreported expectations.
    void finish();

private:
    void send(const std::string& line);

    const Util::Scenario& scenario_;
    int report_fd_;
    std::string stdout_path_;
    std::string report_path_;
    size_t output_offset_ = 0;
    std::set<std::string> read_;
    std::set<std::string> reported_;
};

using Card = std::function<void(Context&)>;

struct CardRegistration {
    CardRegistration(const std::string& name, Card card);
};

// Splits "a,b,c". An empty string gives no elements.
std::vector<std::string> splitList(const std::string& text);
std::string joinList(const std::vector<std::string>& items);

} // namespace Sdd
} // namespace Sorrel

// @Card: defines and registers a card.
#define SDD_CARD(name)                                                                  \
    static void card_##name(Sorrel::Sdd::Context& ctx);                                 \
    static Sorrel::Sdd::CardRegistration registration_##name(#name, card_##name);       \
    static void card_##name(Sorrel::Sdd::Context& ctx)

#endif // SDD_H
'
);

-- Template: sdd/fact_utils.h (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/fact_utils.h',
    'sdd/fact_utils.h',
    'sdd_tests',
    'tests/sdd/fact_utils.h',
    'sdd',
    'SORREL SDD Scenario, BypassReview, and FactReader header',
    '#ifndef FACT_UTILS_H
#define FACT_UTILS_H

#include <map>
#include <string>
#include <vector>

namespace Sorrel {
namespace Sdd {
namespace Util {

// One specification: what is given, which card evaluates it, and what must be true.
//
//   Scenario: Loading templates from TissDB SQL script
//   Spec: README TissDB integration
//   Card: tissdb_load_sql_script
//   Timeout: 10
//   Is SqlFile = SQL/templates.sql
//   Expect TableExists = yes
//
// Values may be quoted; "" is the empty string. Scenario, Spec, Card and at least one Expect are required.
struct Scenario {
    std::string name;
    std::string spec;
    std::string card;
    int timeout_sec = 20;
    int line = 0;
    std::map<std::string, std::string> given;
    std::map<std::string, std::string> expected;
};

struct ScenarioFile {
    std::string situation;
    std::vector<Scenario> scenarios;
    std::vector<std::string> errors;  // Anything not understood is an error, never ignored.
};

struct BypassReview {
    std::map<std::string, std::string> card_reasons;
    std::vector<std::string> invalid_entries;
    std::string path;

    static BypassReview load(const std::string& filepath);
};

class FactReader {
public:
    static std::string trim(const std::string& text);
    static std::map<std::string, std::string> readFacts(const std::string& filepath);
    static ScenarioFile readScenarios(const std::string& filepath);
};

} // namespace Util
} // namespace Sdd
} // namespace Sorrel

#endif // FACT_UTILS_H
'
);

-- Template: sdd/fact_utils.cpp (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/fact_utils.cpp',
    'sdd/fact_utils.cpp',
    'sdd_tests',
    'tests/sdd/fact_utils.cpp',
    'sdd',
    'SORREL SDD .facts and bypass.facts parser implementation',
    '#include "fact_utils.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

namespace Sorrel {
namespace Sdd {
namespace Util {

namespace {

std::string unquoted(const std::string& text) {
    if (text.size() >= 2 && text.front() == ''"'' && text.back() == ''"'') {
        return text.substr(1, text.size() - 2);
    }
    return text;
}

bool startsWith(const std::string& text, const std::string& prefix) {
    return text.rfind(prefix, 0) == 0;
}

} // namespace

std::string FactReader::trim(const std::string& text) {
    const size_t start = text.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    return text.substr(start, text.find_last_not_of(" \t\r\n") - start + 1);
}

BypassReview BypassReview::load(const std::string& filepath) {
    BypassReview review;
    review.path = filepath;
    if (filepath.empty() || !fs::exists(filepath)) {
        return review;
    }

    std::ifstream in(filepath);
    if (!in.is_open()) {
        review.invalid_entries.push_back("could not open bypass file: " + filepath);
        return review;
    }

    std::string raw;
    int lineno = 0;
    while (std::getline(in, raw)) {
        ++lineno;
        const std::string line = FactReader::trim(raw);
        if (line.empty() || line[0] == ''#'') continue;

        const size_t eq = line.find(''='');
        if (eq == std::string::npos) {
            review.invalid_entries.push_back(
                filepath + ":" + std::to_string(lineno) + ": missing ''= <reason>''");
            continue;
        }
        const std::string card = FactReader::trim(line.substr(0, eq));
        const std::string reason = FactReader::trim(line.substr(eq + 1));
        if (card.empty() || reason.empty()) {
            review.invalid_entries.push_back(
                filepath + ":" + std::to_string(lineno) +
                ": bypass entry requires both card name and reason");
            continue;
        }
        review.card_reasons[card] = reason;
    }
    return review;
}

std::map<std::string, std::string> FactReader::readFacts(const std::string& filepath) {
    std::map<std::string, std::string> facts;
    std::ifstream file(filepath);
    if (!file.is_open()) {
        return facts;
    }

    std::string line;
    while (std::getline(file, line)) {
        const std::string t = trim(line);
        if (t.empty() || t[0] == ''#'') continue;

        if (startsWith(t, "Situation: ")) {
            facts["Situation"] = trim(t.substr(11));
            continue;
        }

        const size_t space_pos = t.find('' '');
        if (space_pos == std::string::npos) continue;
        const std::string rest = t.substr(space_pos + 1);
        const size_t eq_pos = rest.find(''='');
        if (eq_pos != std::string::npos) {
            const std::string key = trim(rest.substr(0, eq_pos));
            const std::string value = unquoted(trim(rest.substr(eq_pos + 1)));
            facts[key] = value;
        }
    }
    return facts;
}

ScenarioFile FactReader::readScenarios(const std::string& filepath) {
    ScenarioFile file;
    std::ifstream in(filepath);
    if (!in.is_open()) {
        file.errors.push_back("could not open " + filepath);
        return file;
    }

    std::string raw;
    int number = 0;
    auto problem = [&](const std::string& what) {
        file.errors.push_back(filepath + ":" + std::to_string(number) + ": " + what);
    };

    Scenario* current = nullptr;
    while (std::getline(in, raw)) {
        ++number;
        const std::string line = trim(raw);
        if (line.empty() || line[0] == ''#'') continue;

        if (startsWith(line, "Situation: ")) {
            file.situation = trim(line.substr(11));
        } else if (startsWith(line, "Scenario: ")) {
            file.scenarios.emplace_back();
            current = &file.scenarios.back();
            current->name = trim(line.substr(10));
            current->line = number;
        } else if (!current) {
            problem("outside any scenario: " + line);
        } else if (startsWith(line, "Spec: ")) {
            current->spec = trim(line.substr(6));
        } else if (startsWith(line, "Card: ")) {
            current->card = trim(line.substr(6));
        } else if (startsWith(line, "Timeout: ")) {
            current->timeout_sec = std::atoi(line.c_str() + 9);
            if (current->timeout_sec <= 0) {
                problem("bad timeout: " + line);
            }
        } else if (startsWith(line, "Is ") || startsWith(line, "Expect ")) {
            const bool is_given = startsWith(line, "Is ");
            const size_t key_at = is_given ? 3 : 7;
            const size_t equals = line.find(" = ");
            const bool empty_value =
                equals == std::string::npos &&
                line.size() > 2 &&
                line.compare(line.size() - 2, 2, " =") == 0;
            if (equals == std::string::npos && !empty_value) {
                problem("expected ''Key = value'': " + line);
                continue;
            }
            const std::string key = trim(
                line.substr(key_at, (empty_value ? line.size() - 2 : equals) - key_at));
            const std::string value = empty_value
                ? ""
                : unquoted(trim(line.substr(equals + 3)));
            auto& target = is_given ? current->given : current->expected;
            if (target.count(key)) {
                problem("repeated key: " + key);
            }
            target[key] = value;
        } else {
            problem("not understood: " + line);
        }
    }

    for (const auto& scenario : file.scenarios) {
        const std::string where = filepath + ":" + std::to_string(scenario.line) +
                                  ": ''" + scenario.name + "'' ";
        if (scenario.card.empty()) file.errors.push_back(where + "names no card");
        if (scenario.expected.empty()) file.errors.push_back(where + "expects nothing");
        if (scenario.spec.empty()) file.errors.push_back(where + "cites no spec");
    }
    if (file.scenarios.empty() && file.errors.empty()) {
        file.errors.push_back(filepath + ": no scenarios");
    }
    return file;
}

} // namespace Util
} // namespace Sdd
} // namespace Sorrel
'
);

-- Template: sdd/sdd_runner.cpp (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/sdd_runner.cpp',
    'sdd/sdd_runner.cpp',
    'sdd_tests',
    'tests/sdd/sdd_runner.cpp',
    'sdd',
    'Cross-platform SORREL SDD isolated scenario runner',
    '// Cross-platform SORREL SDD Runner (aligned with quanta_lista and quanta_glia).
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
        if (c == ''\n'' || c == ''\r'') c = '' '';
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
    while (std::getline(stream, item, '','')) {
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
        if (c == ''"'') quoted += "\\\"";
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
    cmd_buf.push_back(''\0'');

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
        if (!line.empty() && line.back() == ''\r'') line.pop_back();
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
                          << " for ''" << scenario.name << "''" << std::endl;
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
'
);

-- Template: sdd/cards/project_cards.cpp (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/cards/project_cards.cpp',
    'sdd/cards/project_cards.cpp',
    'sdd_tests',
    'tests/sdd/cards/{{class_name}}Cards.cpp',
    'sdd',
    'Starter SORREL SDD cards with harness self-test cards',
    '#include "../sdd.h"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <thread>

namespace fs = std::filesystem;
using namespace Sorrel::Sdd;

// ------------------------------------------------------------------
// Harness self-test cards (proving the SDD harness can fail)
// ------------------------------------------------------------------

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

// ------------------------------------------------------------------
// Project verification cards for {{class_name}}
// ------------------------------------------------------------------

SDD_CARD(project_metadata) {
    const std::string requested = ctx.given("Field");
    if (requested == "name") {
        ctx.actual("Value", "{{project_name}}");
    } else if (requested == "version") {
        ctx.actual("Value", "{{version}}");
    } else if (requested == "author") {
        ctx.actual("Value", "{{author}}");
    } else {
        ctx.actual("Value", "unknown");
    }
}

SDD_CARD(list_roundtrip) {
    const auto items = splitList(ctx.given("Items"));
    ctx.actual("Count", items.size());
    ctx.actual("Joined", joinList(items));
}
'
);

-- Template: sdd/facts/project.facts (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/facts/project.facts',
    'sdd/facts/project.facts',
    'sdd_tests',
    'tests/sdd/facts/{{project_name}}.facts',
    'sdd',
    'Starter Specification-by-Data .facts scenarios file',
    '# {{class_name}} Production Facts (SORREL SDD)
# Each expected value comes from a specification cited on Spec, never from what
# the code happens to do. Do not change an expectation just to pass.
Situation: {{class_name}} Baseline Verification

Scenario: Project metadata exposes configured project name
Spec: README.md project identity
Card: project_metadata
Is Field = name
Expect Value = {{project_name}}

Scenario: Project metadata exposes configured version
Spec: README.md version
Card: project_metadata
Is Field = version
Expect Value = {{version}}

Scenario: SDD list utilities preserve order and count
Spec: SORREL SDD list helpers
Card: list_roundtrip
Is Items = alpha,beta,gamma
Expect Count = 3
Expect Joined = alpha,beta,gamma
'
);

-- Template: sdd/facts/environment.facts (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/facts/environment.facts',
    'sdd/facts/environment.facts',
    'sdd_tests',
    'tests/sdd/facts/environment.facts',
    'sdd',
    'SORREL SDD environment facts file',
    'Situation: Default
# Environment facts for {{class_name}} SDD suite

Is project_name = {{project_name}}
Is project_version = {{version}}
Is cpp_standard = 17
'
);

-- Template: sdd/facts/bypass.facts (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/facts/bypass.facts',
    'sdd/facts/bypass.facts',
    'sdd_tests',
    'tests/sdd/facts/bypass.facts',
    'sdd',
    'SORREL SDD bypass review configuration file',
    '# SORREL SDD Bypass Review File
# Format: <card_name> = <explicit reason for temporary bypass>
# Any entry missing a card name or reason halts the SDD suite with exit code 2.
'
);

-- Template: sdd/sorrel_checkins.md (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/sorrel_checkins.md',
    'sdd/sorrel_checkins.md',
    'sdd_tests',
    'tests/sdd/sorrel_checkins.md',
    'sdd',
    'SORREL SDD planned work checkins log',
    '# Sorrel Checkins (Planned or Deferred Work)

## {{class_name}} SDD Backlog
- [ ] Add domain-specific SDD cards in `tests/sdd/cards/{{class_name}}Cards.cpp`.
- [ ] Add specification-backed scenarios in `tests/sdd/facts/{{project_name}}.facts`.
'
);

-- Template: sdd/sorrel_checkouts.md (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/sorrel_checkouts.md',
    'sdd/sorrel_checkouts.md',
    'sdd_tests',
    'tests/sdd/sorrel_checkouts.md',
    'sdd',
    'SORREL SDD verified outcomes checkouts log',
    '# Sorrel Checkouts (Completed and Verified Work)

## Initial SORREL SDD Configuration
- **Capability**: Configured SORREL SDD runner, fact parser, bypass review, harness self-test, and starter cards for `{{project_name}}`.
- **Artifacts**: `tests/sdd/sdd.h`, `tests/sdd/fact_utils.{h,cpp}`, `tests/sdd/sdd_runner.cpp`, `tests/sdd/cards/{{class_name}}Cards.cpp`, `tests/sdd/facts/{{project_name}}.facts`, `tests/sdd/facts/bypass.facts`, `tests/sdd/selftest/`.
- **Observation**: Ready for empirical execution via `make -C tests/sdd test` or CMake target `{{project_name}}_sdd_tests`.
'
);

-- Template: sdd/README.md (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/README.md',
    'sdd/README.md',
    'sdd_tests',
    'tests/sdd/README.md',
    'sdd',
    'SORREL SDD test configuration guide',
    '# {{class_name}} - SORREL SDD Test Suite

This directory configures **Specification-by-Data (SORREL SDD)** tests modeled on `quanta_lista` and `quanta_glia`.

## Structure
- `sdd.h`: `Sorrel::Sdd::Context` and `SDD_CARD(name)` registration macro.
- `fact_utils.h` / `fact_utils.cpp`: Parser for `.facts` scenarios (`Situation:`, `Scenario:`, `Spec:`, `Card:`, `Timeout:`, `Is`, `Expect`) and `bypass.facts`.
- `sdd_runner.cpp`: Cross-platform isolated scenario runner (per-scenario process & temporary working directory).
- `cards/{{class_name}}Cards.cpp`: Registered C++ cards evaluated against `.facts` files.
- `facts/{{project_name}}.facts`: Specification-backed scenarios and expected values.
- `facts/bypass.facts`: Explicit bypass review ledger (entries without reasons fail with exit status 2).
- `selftest/`: Proves the harness detects failures, crashes, hangs, unused facts, and syntax errors.
- `sorrel_checkins.md` / `sorrel_checkouts.md`: Planned vs. empirically verified SDD work logs.

## Running
```bash
# Using Makefile
make -C tests/sdd test

# Or directly with g++
g++ -std=c++17 -Itests/sdd tests/sdd/sdd_runner.cpp tests/sdd/fact_utils.cpp tests/sdd/cards/{{class_name}}Cards.cpp -o run_sdd_tests
./run_sdd_tests tests/sdd/facts/{{project_name}}.facts
```
'
);

-- Template: sdd/Makefile (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/Makefile',
    'sdd/Makefile',
    'sdd_tests',
    'tests/sdd/Makefile',
    'sdd',
    'Cross-platform SORREL SDD Makefile (Windows & Linux)',
    '# Builds and runs the {{class_name}} SORREL SDD suite (Linux, macOS, Windows MinGW).
CXX ?= g++
CXXFLAGS ?= -std=c++17 -O1 -Wall -Wextra -I.

ifeq ($(OS),Windows_NT)
  EXT = .exe
  RUN_PREFIX = .\
  SELFTEST_CMD = powershell -ExecutionPolicy Bypass -File selftest\run_selftest.ps1 -Runner .\$(TARGET)
  RM_CMD = if exist $(TARGET) del /Q /F $(TARGET)
else
  EXT =
  RUN_PREFIX = ./
  SELFTEST_CMD = bash ./selftest/run_selftest.sh ./$(TARGET)
  RM_CMD = rm -f $(TARGET)
endif

TARGET = run_sdd_tests$(EXT)
SRCS = sdd_runner.cpp fact_utils.cpp cards/{{class_name}}Cards.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

selftest: $(TARGET)
	$(SELFTEST_CMD)

test: $(TARGET)
	$(RUN_PREFIX)$(TARGET) facts/{{project_name}}.facts

list: $(TARGET)
	$(RUN_PREFIX)$(TARGET) --list

clean:
	$(RM_CMD)

.PHONY: all selftest test list clean
'
);

-- Template: sdd/run_sdd_suite.sh (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/run_sdd_suite.sh',
    'sdd/run_sdd_suite.sh',
    'sdd_tests',
    'tests/sdd/run_sdd_suite.sh',
    'sdd',
    'SORREL SDD suite runner script for Linux, macOS, and Windows Git Bash',
    '#!/usr/bin/env bash
# Builds and runs the {{class_name}} SORREL SDD suite (Linux / macOS / Windows Git Bash).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$SCRIPT_DIR"

EXT=""
case "$(uname -s 2>/dev/null || printf '''')" in
    MINGW*|MSYS*|CYGWIN*) EXT=".exe" ;;
esac
[ "${OS:-}" = "Windows_NT" ] && EXT=".exe"

TARGET="./run_sdd_tests${EXT}"
g++ -std=c++17 -O1 -Wall -Wextra -I. sdd_runner.cpp fact_utils.cpp cards/{{class_name}}Cards.cpp -o "$TARGET"

bash ./selftest/run_selftest.sh "$TARGET"
"$TARGET" facts/{{project_name}}.facts
echo "{{class_name}} SDD SUITE PASSED"
'
);

-- Template: sdd/run_sdd_suite.ps1 (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/run_sdd_suite.ps1',
    'sdd/run_sdd_suite.ps1',
    'sdd_tests',
    'tests/sdd/run_sdd_suite.ps1',
    'sdd',
    'SORREL SDD suite runner script for Windows PowerShell and Linux pwsh',
    '# Builds and runs the {{class_name}} SORREL SDD suite (Windows PowerShell & Linux/macOS pwsh).
$ErrorActionPreference = "Stop"

function Test-IsWindowsPlatform {
    if ($env:OS -eq "Windows_NT") { return $true }
    if (Get-Variable -Name IsWindows -ErrorAction SilentlyContinue) {
        return [bool]$IsWindows
    }
    return $false
}

Push-Location $PSScriptRoot
try {
    $Ext = if (Test-IsWindowsPlatform) { ".exe" } else { "" }
    $Target = Join-Path $PSScriptRoot ("run_sdd_tests" + $Ext)
    $CardsFile = Join-Path (Join-Path $PSScriptRoot "cards") "{{class_name}}Cards.cpp"
    $FactsFile = Join-Path (Join-Path $PSScriptRoot "facts") "{{project_name}}.facts"
    $SelftestScript = Join-Path (Join-Path $PSScriptRoot "selftest") "run_selftest.ps1"

    & g++ -std=c++17 -O1 -Wall -Wextra -I. sdd_runner.cpp fact_utils.cpp $CardsFile -o $Target
    if ($LASTEXITCODE -ne 0) { throw "Failed to compile SORREL SDD runner." }

    & $SelftestScript -Runner $Target
    if ($LASTEXITCODE -ne 0) { throw "SDD harness self-test failed." }

    & $Target $FactsFile
    if ($LASTEXITCODE -ne 0) { throw "SDD scenarios failed." }

    Write-Host "{{class_name}} SDD SUITE PASSED" -ForegroundColor Green
} finally {
    Pop-Location
}
'
);

-- Template: sdd/selftest/run_selftest.sh (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/selftest/run_selftest.sh',
    'sdd/selftest/run_selftest.sh',
    'sdd_tests',
    'tests/sdd/selftest/run_selftest.sh',
    'sdd',
    'SORREL SDD harness self-test script (POSIX)',
    '#!/usr/bin/env bash
# Proves the SORREL SDD harness can fail: each broken facts file must be reported as what it is.
# Compatible with Linux, macOS, WSL, and Windows Git Bash / MSYS2.
# Usage: run_selftest.sh <sdd runner>
set -uo pipefail

runner="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"
work="$(mktemp -d)"
trap ''rm -rf "${work:?}"'' EXIT
cd "$work"
failures=0

scenario() {  # scenario <file> <card> <extra lines>
    printf ''Scenario: under test\nSpec: self-test\nCard: %s\n%b\n'' "$2" "$3" > "$1"
}

check() {
    local what="$1" expected="$2" text="$3"
    shift 3
    local output status
    output="$("$runner" "$@" 2>&1)"
    status=$?
    output="${output//$''\r''/}"
    if [ "$status" != "$expected" ] || ! grep -qF -- "$text" <<<"$output"; then
        echo "not ok - $what: exit $status, expected $expected and [$text], got:"
        sed ''s/^/    /'' <<<"$output"
        failures=$((failures + 1))
    else
        echo "ok - $what"
    fi
}

scenario right.facts selftest_reports ''Is Input = x\nExpect Value = x''
check "a true expectation passes" 0 "1 passed, 0 failed" right.facts

scenario wrong.facts selftest_reports ''Is Input = x\nExpect Value = y''
check "a false expectation fails" 1 "expected [y], got [x]" wrong.facts

scenario abort.facts selftest_crash ''Expect Value = reached''
check "an abort fails even after passing checks" 1 "CRASHED" abort.facts

scenario segv.facts selftest_segfault ''Expect Value = reached''
check "a segfault fails, and the run continues" 1 "CRASHED" segv.facts right.facts
check "the run continues past a crash" 1 "1 passed, 1 failed" segv.facts right.facts

scenario hang.facts selftest_hang ''Timeout: 1\nExpect Value = reached''
check "a hang fails" 1 "HUNG" hang.facts

scenario throw.facts selftest_throw ''Expect Value = reached''
check "an exception fails" 1 "threw an exception: deliberate" throw.facts

scenario exit.facts selftest_exit ''Expect Value = reached''
check "exiting early fails, even with status 0" 1 "stopped early" exit.facts

scenario unused.facts selftest_reports ''Is Input = x\nIs Ignored = z\nExpect Value = x''
check "a fact the card never reads fails" 1 "fact never used: Ignored" unused.facts

scenario unevaluated.facts selftest_reports ''Is Input = x\nExpect Value = x\nExpect Other = y''
check "an expectation never evaluated fails" 1 "expectation never evaluated: Other" unevaluated.facts

scenario nothing.facts selftest_nothing ''Expect Value = x''
check "a card that does nothing fails" 1 "expectation never evaluated: Value" nothing.facts

scenario missing_fact.facts selftest_reports ''Expect Value =''
check "asking for an absent fact fails" 1 "does not give: Input" missing_fact.facts

scenario stray.facts selftest_stray_file ''Is Marker = a\nExpect Value = yes\nExpect Isolated = a''
scenario stray2.facts selftest_stray_file ''Is Marker = b\nExpect Value = yes\nExpect Isolated = b''
check "scenarios do not share a directory" 0 "2 passed, 0 failed" stray.facts stray2.facts
[ ! -e left_behind.txt ] && echo "ok - nothing is left where the suite was run" || { echo "not ok - files left behind"; failures=$((failures + 1)); }

check "a missing facts file cannot pass" 2 "could not open" no_such.facts
: > empty.facts
check "an empty facts file cannot pass" 2 "no scenarios" empty.facts
printf ''Scenario: x\nSpec: s\nCard: selftest_reports\nIs Input = x\nExpct Value = x\n'' > typo.facts
check "a misspelt line cannot be ignored" 2 "not understood" typo.facts
printf ''Scenario: x\nSpec: s\nCard: no_such_card\nExpect Value = x\n'' > card.facts
check "an unknown card cannot pass" 2 "no card named" card.facts
printf ''Scenario: x\nSpec: s\nCard: selftest_reports\nIs Input = x\n'' > none.facts
check "a scenario that expects nothing cannot pass" 2 "expects nothing" none.facts
printf ''Scenario: x\nCard: selftest_reports\nIs Input = x\nExpect Value = x\n'' > nospec.facts
check "a scenario with no source cannot pass" 2 "cites no spec" nospec.facts
printf ''Scenario: x\nSpec: s\nCard: selftest_reports\nIs Input = x\nExpect Value = x\nExpect Value = y\n'' > repeat.facts
check "a repeated key cannot hide one" 2 "repeated key" repeat.facts
printf ''selftest_reports =\n'' > bad_bypass.facts
check "an invalid bypass entry cannot pass" 2 "Invalid bypass" --bypass bad_bypass.facts right.facts
check "no arguments cannot pass" 2 "Usage"

if [ "$failures" != 0 ]; then
    echo "The SDD harness is not trustworthy: $failures self-test check(s) failed." >&2
    exit 1
fi
echo "The SDD harness can fail: all self-test checks behaved."
'
);

-- Template: sdd/selftest/run_selftest.ps1 (sdd)
INSERT INTO templates (_id, template_key, project_name, file_path, category, description, content) VALUES (
    'sdd/selftest/run_selftest.ps1',
    'sdd/selftest/run_selftest.ps1',
    'sdd_tests',
    'tests/sdd/selftest/run_selftest.ps1',
    'sdd',
    'SORREL SDD harness self-test script (PowerShell)',
    '# Proves the SORREL SDD harness can fail: each broken facts file must be reported as what it is.
# If a check here fails, the suite''s passes mean nothing.
# Usage: powershell -ExecutionPolicy Bypass -File tests/sdd/selftest/run_selftest.ps1 <sdd_runner.exe>

param(
    [Parameter(Mandatory = $true)]
    [string]$Runner
)

$ErrorActionPreference = "Continue"
$RunnerPath = (Resolve-Path $Runner).Path
$WorkDir = Join-Path ([System.IO.Path]::GetTempPath()) ("quanta_sdd_selftest_" + [System.Guid]::NewGuid().ToString("N"))
New-Item -ItemType Directory -Path $WorkDir -Force | Out-Null
$PrevLocation = Get-Location
Set-Location $WorkDir

$script:Failures = 0

function Write-Scenario {
    param([string]$FileName, [string]$CardName, [string]$ExtraLines)
    $content = "Scenario: under test`nSpec: self-test`nCard: $CardName`n$ExtraLines`n"
    [System.IO.File]::WriteAllText((Join-Path $WorkDir $FileName), $content, (New-Object System.Text.UTF8Encoding($false)))
}

function Write-RawFile {
    param([string]$FileName, [string]$Content)
    [System.IO.File]::WriteAllText((Join-Path $WorkDir $FileName), $Content, (New-Object System.Text.UTF8Encoding($false)))
}

function Invoke-Check {
    param(
        [string]$What,
        [int]$ExpectedExit,
        [string]$ExpectedText,
        [string[]]$RunnerArgs
    )
    $out = (& $RunnerPath @RunnerArgs 2>&1 | Out-String)
    $status = $LASTEXITCODE
    if (($status -ne $ExpectedExit) -or (-not $out.Contains($ExpectedText))) {
        Write-Host "not ok - ${What}: exit $status, expected $ExpectedExit and [$ExpectedText], got:"
        $out -split "`r?`n" | ForEach-Object { Write-Host "    $_" }
        $script:Failures++
    } else {
        Write-Host "ok - $What"
    }
}

try {
    Write-Scenario "right.facts" "selftest_reports" "Is Input = x`nExpect Value = x"
    Invoke-Check "a true expectation passes" 0 "1 passed, 0 failed" @("right.facts")

    Write-Scenario "wrong.facts" "selftest_reports" "Is Input = x`nExpect Value = y"
    Invoke-Check "a false expectation fails" 1 "expected [y], got [x]" @("wrong.facts")

    Write-Scenario "abort.facts" "selftest_crash" "Expect Value = reached"
    Invoke-Check "an abort fails even after passing checks" 1 "CRASHED" @("abort.facts")

    Write-Scenario "segv.facts" "selftest_segfault" "Expect Value = reached"
    Invoke-Check "a segfault fails, and the run continues" 1 "CRASHED" @("segv.facts", "right.facts")
    Invoke-Check "the run continues past a crash" 1 "1 passed, 1 failed" @("segv.facts", "right.facts")

    Write-Scenario "hang.facts" "selftest_hang" "Timeout: 1`nExpect Value = reached"
    Invoke-Check "a hang fails" 1 "HUNG" @("hang.facts")

    Write-Scenario "throw.facts" "selftest_throw" "Expect Value = reached"
    Invoke-Check "an exception fails" 1 "threw an exception: deliberate" @("throw.facts")

    Write-Scenario "exit.facts" "selftest_exit" "Expect Value = reached"
    Invoke-Check "exiting early fails, even with status 0" 1 "stopped early" @("exit.facts")

    Write-Scenario "unused.facts" "selftest_reports" "Is Input = x`nIs Ignored = z`nExpect Value = x"
    Invoke-Check "a fact the card never reads fails" 1 "fact never used: Ignored" @("unused.facts")

    Write-Scenario "unevaluated.facts" "selftest_reports" "Is Input = x`nExpect Value = x`nExpect Other = y"
    Invoke-Check "an expectation never evaluated fails" 1 "expectation never evaluated: Other" @("unevaluated.facts")

    Write-Scenario "nothing.facts" "selftest_nothing" "Expect Value = x"
    Invoke-Check "a card that does nothing fails" 1 "expectation never evaluated: Value" @("nothing.facts")

    Write-Scenario "missing_fact.facts" "selftest_reports" "Expect Value ="
    Invoke-Check "asking for an absent fact fails" 1 "does not give: Input" @("missing_fact.facts")

    Write-Scenario "stray.facts" "selftest_stray_file" "Is Marker = a`nExpect Value = yes`nExpect Isolated = a"
    Write-Scenario "stray2.facts" "selftest_stray_file" "Is Marker = b`nExpect Value = yes`nExpect Isolated = b"
    Invoke-Check "scenarios do not share a directory" 0 "2 passed, 0 failed" @("stray.facts", "stray2.facts")
    if (-not (Test-Path (Join-Path $WorkDir "left_behind.txt"))) {
        Write-Host "ok - nothing is left where the suite was run"
    } else {
        Write-Host "not ok - files left behind"
        $script:Failures++
    }

    Invoke-Check "a missing facts file cannot pass" 2 "could not open" @("no_such.facts")
    Write-RawFile "empty.facts" ""
    Invoke-Check "an empty facts file cannot pass" 2 "no scenarios" @("empty.facts")
    Write-RawFile "typo.facts" "Scenario: x`nSpec: s`nCard: selftest_reports`nIs Input = x`nExpct Value = x`n"
    Invoke-Check "a misspelt line cannot be ignored" 2 "not understood" @("typo.facts")
    Write-RawFile "card.facts" "Scenario: x`nSpec: s`nCard: no_such_card`nExpect Value = x`n"
    Invoke-Check "an unknown card cannot pass" 2 "no card named" @("card.facts")
    Write-RawFile "none.facts" "Scenario: x`nSpec: s`nCard: selftest_reports`nIs Input = x`n"
    Invoke-Check "a scenario that expects nothing cannot pass" 2 "expects nothing" @("none.facts")
    Write-RawFile "nospec.facts" "Scenario: x`nCard: selftest_reports`nIs Input = x`nExpect Value = x`n"
    Invoke-Check "a scenario with no source cannot pass" 2 "cites no spec" @("nospec.facts")
    Write-RawFile "repeat.facts" "Scenario: x`nSpec: s`nCard: selftest_reports`nIs Input = x`nExpect Value = x`nExpect Value = y`n"
    Invoke-Check "a repeated key cannot hide one" 2 "repeated key" @("repeat.facts")
    Write-RawFile "bad_bypass.facts" "selftest_reports =`n"
    Invoke-Check "an invalid bypass entry cannot pass" 2 "Invalid bypass" @("--bypass", "bad_bypass.facts", "right.facts")
    Invoke-Check "no arguments cannot pass" 2 "Usage" @()

    if ($script:Failures -ne 0) {
        Write-Error "The SDD harness is not trustworthy: $script:Failures self-test check(s) failed."
        exit 1
    }
    Write-Host "The SDD harness can fail: all self-test checks behaved."
    exit 0
} finally {
    Set-Location $PrevLocation
    if (Test-Path $WorkDir) {
        Remove-Item -Recurse -Force -ErrorAction SilentlyContinue $WorkDir
    }
}
'
);

-- End of Template Data
