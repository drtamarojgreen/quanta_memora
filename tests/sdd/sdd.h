#ifndef SDD_H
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

    // Reports what actually happened, to compare with the file's expectation of this key.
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
