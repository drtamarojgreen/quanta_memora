#include "fact_utils.h"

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
    if (text.size() >= 2 && text.front() == '"' && text.back() == '"') {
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
        if (line.empty() || line[0] == '#') continue;

        const size_t eq = line.find('=');
        if (eq == std::string::npos) {
            review.invalid_entries.push_back(
                filepath + ":" + std::to_string(lineno) + ": missing '= <reason>'");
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
        if (t.empty() || t[0] == '#') continue;

        if (startsWith(t, "Situation: ")) {
            facts["Situation"] = trim(t.substr(11));
            continue;
        }

        const size_t space_pos = t.find(' ');
        if (space_pos == std::string::npos) continue;
        const std::string rest = t.substr(space_pos + 1);
        const size_t eq_pos = rest.find('=');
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
        if (line.empty() || line[0] == '#') continue;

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
                problem("expected 'Key = value': " + line);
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
                                  ": '" + scenario.name + "' ";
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
