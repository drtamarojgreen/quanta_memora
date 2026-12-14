#include "TissDBStore.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace Memora {

namespace {

std::string trimWhitespace(const std::string& text) {
    size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

bool hasExecutableSql(const std::string& statement) {
    size_t i = 0;
    while (i < statement.size()) {
        if (std::isspace(static_cast<unsigned char>(statement[i]))) {
            ++i;
            continue;
        }
        if (statement[i] == '-' && i + 1 < statement.size() && statement[i + 1] == '-') {
            while (i < statement.size() && statement[i] != '\n') {
                ++i;
            }
            continue;
        }
        if (statement[i] == '/' && i + 1 < statement.size() && statement[i + 1] == '*') {
            i += 2;
            while (i + 1 < statement.size() && !(statement[i] == '*' && statement[i + 1] == '/')) {
                ++i;
            }
            if (i + 1 < statement.size()) {
                i += 2;
            }
            continue;
        }
        return true;
    }
    return false;
}

} // namespace

TissDBStore::TissDBStore(const std::string& data_dir) : data_dir_(data_dir) {
    if (data_dir_.empty()) {
        throw std::invalid_argument("TissDB data directory must not be empty.");
    }
    fs::create_directories(data_dir_);
    storage_ = std::make_unique<TissDB::Storage::LSMTree>(data_dir_);
}

TissDBStore::~TissDBStore() {
    shutdown();
}

void TissDBStore::shutdown() {
    if (!is_shutdown_ && storage_) {
        storage_->shutdown();
        is_shutdown_ = true;
    }
}

std::vector<std::string> TissDBStore::splitSqlStatements(const std::string& sql_script) {
    std::vector<std::string> statements;
    std::string current;
    bool in_single_quote = false;
    bool in_line_comment = false;
    bool in_block_comment = false;

    for (size_t i = 0; i < sql_script.size(); ++i) {
        char c = sql_script[i];
        char next = (i + 1 < sql_script.size()) ? sql_script[i + 1] : '\0';

        if (in_line_comment) {
            current += c;
            if (c == '\n') {
                in_line_comment = false;
            }
            continue;
        }

        if (in_block_comment) {
            current += c;
            if (c == '*' && next == '/') {
                current += next;
                ++i;
                in_block_comment = false;
            }
            continue;
        }

        if (in_single_quote) {
            current += c;
            if (c == '\'') {
                if (next == '\'') {
                    current += next;
                    ++i;
                } else {
                    in_single_quote = false;
                }
            }
            continue;
        }

        if (c == '-' && next == '-') {
            in_line_comment = true;
            current += c;
            current += next;
            ++i;
            continue;
        }

        if (c == '/' && next == '*') {
            in_block_comment = true;
            current += c;
            current += next;
            ++i;
            continue;
        }

        if (c == '\'') {
            in_single_quote = true;
            current += c;
            continue;
        }

        if (c == ';') {
            std::string trimmed = trimWhitespace(current);
            if (!trimmed.empty() && hasExecutableSql(trimmed)) {
                statements.push_back(std::move(trimmed));
            }
            current.clear();
            continue;
        }

        current += c;
    }

    if (in_single_quote) {
        throw std::runtime_error("Unterminated string literal in SQL script.");
    }
    if (in_block_comment) {
        throw std::runtime_error("Unterminated block comment in SQL script.");
    }

    std::string tail = trimWhitespace(current);
    if (!tail.empty() && hasExecutableSql(tail)) {
        statements.push_back(std::move(tail));
    }
    return statements;
}

std::size_t TissDBStore::executeSqlScript(const std::string& sql_script) {
    if (!storage_ || is_shutdown_) {
        throw std::runtime_error("TissDBStore is shut down.");
    }
    std::vector<std::string> statements = splitSqlStatements(sql_script);
    std::size_t executed = 0;
    for (size_t idx = 0; idx < statements.size(); ++idx) {
        try {
            TissDB::Query::Parser parser;
            TissDB::Query::Executor executor(*storage_);
            executor.execute(parser.parse(statements[idx]), {});
            ++executed;
        } catch (const std::exception& e) {
            throw std::runtime_error(
                "TissDB SQL error at statement #" + std::to_string(idx + 1) + ": " + e.what());
        }
    }
    return executed;
}

std::size_t TissDBStore::loadSqlFile(const std::string& sql_file_path) {
    std::ifstream file(sql_file_path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open SQL script: " + sql_file_path);
    }
    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();

    // Normalize CRLF to LF so multi-line template strings are consistent across platforms.
    std::string normalized;
    normalized.reserve(content.size());
    for (size_t i = 0; i < content.size(); ++i) {
        if (content[i] == '\r' && i + 1 < content.size() && content[i + 1] == '\n') {
            continue;
        }
        normalized += content[i];
    }
    return executeSqlScript(normalized);
}

TissDB::Query::QueryResult TissDBStore::query(
    const std::string& sql,
    const std::vector<TissDB::Query::Literal>& params) const {
    if (!storage_ || is_shutdown_) {
        throw std::runtime_error("TissDBStore is shut down.");
    }
    TissDB::Query::Parser parser;
    TissDB::Query::Executor executor(*storage_);
    return executor.execute(parser.parse(sql), params);
}

bool TissDBStore::hasTable(const std::string& table_name) const {
    if (!storage_ || is_shutdown_) {
        return false;
    }
    const auto cols = storage_->list_collections();
    return std::find(cols.begin(), cols.end(), table_name) != cols.end();
}

std::string TissDBStore::getStringField(
    const TissDB::Document& doc,
    const std::string& key,
    const std::string& default_val) {
    for (const auto& elem : doc.elements) {
        if (elem.key == key) {
            if (const auto* s = std::get_if<std::string>(&elem.value)) {
                return *s;
            }
            if (const auto* n = std::get_if<double>(&elem.value)) {
                std::ostringstream oss;
                oss << *n;
                return oss.str();
            }
            if (const auto* b = std::get_if<bool>(&elem.value)) {
                return *b ? "true" : "false";
            }
        }
    }
    return default_val;
}

} // namespace Memora
