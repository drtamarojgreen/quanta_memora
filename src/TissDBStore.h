#ifndef TISSDB_STORE_H
#define TISSDB_STORE_H

#include "query/ast.h"
#include "query/executor.h"
#include "query/parser.h"
#include "storage/lsm_tree.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace Memora {

/**
 * @brief Embedded TissDB store capable of executing SQL scripts and running TissQL queries.
 */
class TissDBStore {
public:
    /**
     * @brief Opens or creates a TissDB storage instance in data_dir.
     * @param data_dir Path to the TissDB data directory (WAL + SSTables).
     */
    explicit TissDBStore(const std::string& data_dir);

    ~TissDBStore();

    TissDBStore(const TissDBStore&) = delete;
    TissDBStore& operator=(const TissDBStore&) = delete;
    TissDBStore(TissDBStore&&) = delete;
    TissDBStore& operator=(TissDBStore&&) = delete;

    /**
     * @brief Splits a multi-statement SQL script into individual statements.
     * Respects single-quoted string literals (including '' escapes), -- line comments,
     * and block comments.
     */
    static std::vector<std::string> splitSqlStatements(const std::string& sql_script);

    /**
     * @brief Executes a multi-statement SQL script against TissDB.
     * @return Number of SQL statements executed.
     */
    std::size_t executeSqlScript(const std::string& sql_script);

    /**
     * @brief Reads a .sql file from disk and executes all statements against TissDB.
     * @return Number of SQL statements executed.
     */
    std::size_t loadSqlFile(const std::string& sql_file_path);

    /**
     * @brief Executes a single TissQL statement with optional positional parameters.
     */
    TissDB::Query::QueryResult query(
        const std::string& sql,
        const std::vector<TissDB::Query::Literal>& params = {}) const;

    /**
     * @brief Checks whether a table/collection currently exists in TissDB.
     */
    bool hasTable(const std::string& table_name) const;

    /**
     * @brief Flushes and shuts down the underlying TissDB storage engine.
     */
    void shutdown();

    /**
     * @brief Returns the configured TissDB data directory path.
     */
    const std::string& dataDir() const { return data_dir_; }

    /**
     * @brief Extracts a string field value from a TissDB Document, or default_val if absent.
     */
    static std::string getStringField(
        const TissDB::Document& doc,
        const std::string& key,
        const std::string& default_val = "");

private:
    std::string data_dir_;
    mutable std::unique_ptr<TissDB::Storage::LSMTree> storage_;
    bool is_shutdown_ = false;
};

} // namespace Memora

#endif // TISSDB_STORE_H
