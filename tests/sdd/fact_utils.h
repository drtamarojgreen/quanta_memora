#ifndef FACT_UTILS_H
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
