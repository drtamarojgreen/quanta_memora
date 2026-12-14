#include "TemplateLoader.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

void printUsage(const char* prog) {
    std::cout << "Usage: " << prog << " [options]\n\n"
              << "Options:\n"
              << "  --sql <file>        SQL script to load into TissDB (default: SQL/templates.sql)\n"
              << "  --db-dir <dir>      TissDB data directory (default: data/tissdb)\n"
              << "  --no-reload         Open existing TissDB without re-executing the SQL script\n"
              << "  --list              List all stored template keys\n"
              << "  --category <cat>    List template keys matching category (e.g., sdd, docs, build)\n"
              << "  --get <key>         Print the raw template content for <key>\n"
              << "  --query <sql>       Run an arbitrary TissQL query and print row count + IDs\n"
              << "  --verify            Verify templates are loaded and readable from TissDB\n"
              << "  -h, --help          Show this help message\n";
}

} // namespace

int main(int argc, char* argv[]) {
    std::string sql_file = "SQL/templates.sql";
    std::string db_dir = "data/tissdb";
    bool no_reload = false;
    bool list_all = false;
    bool verify = false;
    std::string category_filter;
    std::string get_key;
    std::string custom_query;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "--sql" && i + 1 < argc) {
            sql_file = argv[++i];
        } else if (arg == "--db-dir" && i + 1 < argc) {
            db_dir = argv[++i];
        } else if (arg == "--no-reload") {
            no_reload = true;
        } else if (arg == "--list") {
            list_all = true;
        } else if (arg == "--category" && i + 1 < argc) {
            category_filter = argv[++i];
        } else if (arg == "--get" && i + 1 < argc) {
            get_key = argv[++i];
        } else if (arg == "--query" && i + 1 < argc) {
            custom_query = argv[++i];
        } else if (arg == "--verify") {
            verify = true;
        } else {
            std::cerr << "Unknown or incomplete option: " << arg << "\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    try {
        TemplateLoader loader = no_reload
            ? TemplateLoader::fromDatabase(db_dir)
            : TemplateLoader(sql_file, db_dir, true);

        if (!no_reload) {
            std::cout << "Loaded SQL script '" << sql_file << "' into TissDB at '" << db_dir << "' ("
                      << loader.statementsExecuted() << " statements executed, "
                      << loader.templateCount() << " templates stored)." << std::endl;
        }

        if (list_all) {
            for (const auto& key : loader.listTemplateKeys()) {
                std::cout << key << "\n";
            }
        }

        if (!category_filter.empty()) {
            for (const auto& key : loader.listTemplatesByCategory(category_filter)) {
                std::cout << key << "\n";
            }
        }

        if (!get_key.empty()) {
            std::cout << loader.getTemplate(get_key);
        }

        if (!custom_query.empty()) {
            auto rows = loader.store().query(custom_query);
            std::cout << "Query returned " << rows.size() << " row(s).\n";
            for (const auto& doc : rows) {
                std::cout << "  _id=" << doc.id;
                for (const auto& elem : doc.elements) {
                    if (elem.key == "content") continue;
                    std::cout << " " << elem.key << "="
                              << Memora::TissDBStore::getStringField(doc, elem.key);
                }
                std::cout << "\n";
            }
        }

        if (verify) {
            auto keys = loader.listTemplateKeys();
            if (keys.empty()) {
                std::cerr << "Verification failed: no templates found in TissDB.\n";
                return 1;
            }
            for (const auto& key : keys) {
                std::string content = loader.getTemplate(key);
                if (content.empty()) {
                    std::cerr << "Verification failed: template '" << key << "' is empty.\n";
                    return 1;
                }
            }
            auto sdd_keys = loader.listTemplatesByCategory("sdd");
            std::cout << "Verified " << keys.size() << " template(s) in TissDB ("
                      << sdd_keys.size() << " SDD test configuration template(s))." << std::endl;
        }

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
