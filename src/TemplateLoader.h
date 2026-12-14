#ifndef TEMPLATE_LOADER_H
#define TEMPLATE_LOADER_H

#include "TissDBStore.h"

#include <cstddef>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class TemplateLoader {
public:
    /**
     * @brief Constructs a TemplateLoader backed by TissDB and loads a SQL template script.
     * @param sql_file_path Path to the TissQL script (e.g., "SQL/templates.sql" or "SQL/data.sql").
     * @param db_dir Path to the TissDB data directory (default: "data/tissdb").
     * @param reload_sql If true, executes sql_file_path to populate/refresh TissDB; if false,
     *                   only executes sql_file_path when the templates table is absent or empty.
     */
    explicit TemplateLoader(
        const std::string& sql_file_path,
        const std::string& db_dir = "data/tissdb",
        bool reload_sql = true);

    /**
     * @brief Opens an already-populated TissDB directory without executing a SQL script.
     */
    static TemplateLoader fromDatabase(const std::string& db_dir);

    /**
     * @brief Retrieves the raw content of a template from TissDB by template_key (or file_path).
     * @throws std::out_of_range if the template key is not found.
     */
    std::string getTemplate(const std::string& key) const;

    /**
     * @brief Returns true if a template with the given key exists in TissDB.
     */
    bool hasTemplate(const std::string& key) const;

    /**
     * @brief Retrieves a template from TissDB and performs placeholder substitution.
     */
    std::string getAndSubstitute(
        const std::string& key,
        const std::map<std::string, std::string>& substitutions) const;

    /**
     * @brief Lists all template keys stored in TissDB (sorted alphabetically).
     */
    std::vector<std::string> listTemplateKeys() const;

    /**
     * @brief Lists all template keys in TissDB belonging to a given category (e.g., "sdd", "docs").
     */
    std::vector<std::string> listTemplatesByCategory(const std::string& category) const;

    /**
     * @brief Returns the total number of templates currently stored in TissDB.
     */
    std::size_t templateCount() const;

    /**
     * @brief Returns the number of SQL statements executed during initialization.
     */
    std::size_t statementsExecuted() const { return statements_executed_; }

    /**
     * @brief Returns the underlying TissDBStore for direct TissQL queries.
     */
    const Memora::TissDBStore& store() const { return *store_; }
    Memora::TissDBStore& store() { return *store_; }

private:
    explicit TemplateLoader(std::shared_ptr<Memora::TissDBStore> store);

    void ensureSchema();

    std::shared_ptr<Memora::TissDBStore> store_;
    std::size_t statements_executed_ = 0;
};

#endif // TEMPLATE_LOADER_H
