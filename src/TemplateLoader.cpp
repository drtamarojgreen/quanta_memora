#include "TemplateLoader.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace {

const char* kEnsureTemplatesSchemaSql = R"SQL(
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
)SQL";

bool scriptDefinesTemplatesTable(const std::string& sql_file_path) {
    std::ifstream in(sql_file_path);
    if (!in.is_open()) {
        return false;
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    std::string content = ss.str();
    std::string upper = content;
    std::transform(upper.begin(), upper.end(), upper.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return upper.find("CREATE TABLE") != std::string::npos;
}

} // namespace

TemplateLoader::TemplateLoader(std::shared_ptr<Memora::TissDBStore> store)
    : store_(std::move(store)) {}

TemplateLoader::TemplateLoader(
    const std::string& sql_file_path,
    const std::string& db_dir,
    bool reload_sql) {
    if (reload_sql) {
        // Remove stale WAL from any previous process whose ephemeral TissDB KMS key differs.
        std::error_code ec;
        fs::remove(fs::path(db_dir) / "wal.log", ec);
    }
    store_ = std::make_shared<Memora::TissDBStore>(db_dir);
    bool needs_load = reload_sql || !store_->hasTable("templates") || templateCount() == 0;
    if (needs_load) {
        if (!scriptDefinesTemplatesTable(sql_file_path)) {
            if (reload_sql && store_->hasTable("templates")) {
                store_->query("DROP TABLE IF EXISTS templates");
            }
            ensureSchema();
        }
        statements_executed_ = store_->loadSqlFile(sql_file_path);

        // Save a copy of the loaded SQL script alongside the TissDB directory for cross-process
        // recovery when a new process has a fresh TissDB KMS DEK.
        std::error_code ec;
        fs::copy_file(
            sql_file_path,
            fs::path(db_dir) / "loaded_templates.sql",
            fs::copy_options::overwrite_existing,
            ec);
    }
}

TemplateLoader TemplateLoader::fromDatabase(const std::string& db_dir) {
    auto store = std::make_shared<Memora::TissDBStore>(db_dir);
    TemplateLoader loader(store);
    if (store->hasTable("templates") && loader.templateCount() > 0) {
        return loader;
    }

    const fs::path snapshot = fs::path(db_dir) / "loaded_templates.sql";
    if (fs::exists(snapshot)) {
        store->shutdown();
        std::error_code ec;
        fs::remove(fs::path(db_dir) / "wal.log", ec);
        auto reopened = std::make_shared<Memora::TissDBStore>(db_dir);
        TemplateLoader replayed(reopened);
        if (!scriptDefinesTemplatesTable(snapshot.string())) {
            replayed.ensureSchema();
        }
        replayed.statements_executed_ = reopened->loadSqlFile(snapshot.string());
        return replayed;
    }

    if (!store->hasTable("templates")) {
        throw std::runtime_error(
            "TissDB at '" + db_dir + "' does not contain a 'templates' table. "
            "Load SQL/templates.sql first using memora_tissdb_loader.");
    }
    return loader;
}

void TemplateLoader::ensureSchema() {
    store_->executeSqlScript(kEnsureTemplatesSchemaSql);
}

std::string TemplateLoader::getTemplate(const std::string& key) const {
    auto rows = store_->query(
        "SELECT content FROM templates WHERE template_key = ?",
        {TissDB::Query::Literal{key}});
    if (rows.empty()) {
        // Fallback lookup by file_path for compatibility with legacy callers
        rows = store_->query(
            "SELECT content FROM templates WHERE file_path = ?",
            {TissDB::Query::Literal{key}});
    }
    if (rows.empty()) {
        throw std::out_of_range("Template with key '" + key + "' not found in TissDB.");
    }
    return Memora::TissDBStore::getStringField(rows[0], "content");
}

bool TemplateLoader::hasTemplate(const std::string& key) const {
    if (!store_->hasTable("templates")) {
        return false;
    }
    auto rows = store_->query(
        "SELECT template_key FROM templates WHERE template_key = ?",
        {TissDB::Query::Literal{key}});
    if (!rows.empty()) {
        return true;
    }
    rows = store_->query(
        "SELECT file_path FROM templates WHERE file_path = ?",
        {TissDB::Query::Literal{key}});
    return !rows.empty();
}

std::string TemplateLoader::getAndSubstitute(
    const std::string& key,
    const std::map<std::string, std::string>& substitutions) const {
    std::string content = getTemplate(key);
    for (const auto& pair : substitutions) {
        if (pair.first.empty()) {
            continue;
        }
        size_t pos = content.find(pair.first);
        while (pos != std::string::npos) {
            content.replace(pos, pair.first.length(), pair.second);
            pos = content.find(pair.first, pos + pair.second.length());
        }
    }
    return content;
}

std::vector<std::string> TemplateLoader::listTemplateKeys() const {
    std::vector<std::string> keys;
    if (!store_->hasTable("templates")) {
        return keys;
    }
    auto rows = store_->query("SELECT template_key, file_path FROM templates");
    for (const auto& row : rows) {
        std::string key = Memora::TissDBStore::getStringField(row, "template_key");
        if (key.empty()) {
            key = Memora::TissDBStore::getStringField(row, "file_path");
        }
        if (!key.empty()) {
            keys.push_back(key);
        }
    }
    std::sort(keys.begin(), keys.end());
    return keys;
}

std::vector<std::string> TemplateLoader::listTemplatesByCategory(const std::string& category) const {
    std::vector<std::string> keys;
    if (!store_->hasTable("templates")) {
        return keys;
    }
    auto rows = store_->query(
        "SELECT template_key FROM templates WHERE category = ?",
        {TissDB::Query::Literal{category}});
    for (const auto& row : rows) {
        std::string key = Memora::TissDBStore::getStringField(row, "template_key");
        if (!key.empty()) {
            keys.push_back(key);
        }
    }
    std::sort(keys.begin(), keys.end());
    return keys;
}

std::size_t TemplateLoader::templateCount() const {
    if (!store_->hasTable("templates")) {
        return 0;
    }
    return store_->query("SELECT template_key FROM templates").size();
}
