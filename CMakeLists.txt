cmake_minimum_required(VERSION 3.16)

project(quanta_memora VERSION 2.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ==============================================================================
# TissDB Dependency Resolution (from drtamarojgreen/quanta_tissu)
# ==============================================================================
set(MEMORA_TISSDB_DIR "${CMAKE_SOURCE_DIR}/third_party/tissdb" CACHE PATH
    "Path to TissDB sources installed from drtamarojgreen/quanta_tissu")
option(MEMORA_FETCH_TISSDB "Fetch TissDB from GitHub via FetchContent if not installed locally" ON)

if(NOT EXISTS "${MEMORA_TISSDB_DIR}/storage/lsm_tree.h")
    if(MEMORA_FETCH_TISSDB)
        include(FetchContent)
        message(STATUS "TissDB not found at ${MEMORA_TISSDB_DIR}; fetching quanta_tissu from GitHub...")
        FetchContent_Declare(
            quanta_tissu
            GIT_REPOSITORY https://github.com/drtamarojgreen/quanta_tissu.git
            GIT_TAG main
            GIT_SHALLOW TRUE
        )
        FetchContent_GetProperties(quanta_tissu)
        if(NOT quanta_tissu_POPULATED)
            FetchContent_Populate(quanta_tissu)
        endif()
        set(MEMORA_TISSDB_DIR "${quanta_tissu_SOURCE_DIR}/tissdb")
    endif()
endif()

if(NOT EXISTS "${MEMORA_TISSDB_DIR}/storage/lsm_tree.h")
    message(FATAL_ERROR
        "TissDB sources were not found at '${MEMORA_TISSDB_DIR}'. "
        "Run scripts/install_tissdb.ps1 (Windows) or scripts/install_tissdb.sh (Linux/macOS), "
        "or pass -DMEMORA_TISSDB_DIR=/path/to/tissdb.")
endif()

message(STATUS "Using TissDB from: ${MEMORA_TISSDB_DIR}")

# ==============================================================================
# Embedded TissDB Library (Storage Engine + TissQL Parser & Executor)
# ==============================================================================
set(TISSDB_EMBEDDED_SOURCES
    "${MEMORA_TISSDB_DIR}/common/binary_stream_buffer.cpp"
    "${MEMORA_TISSDB_DIR}/common/checksum.cpp"
    "${MEMORA_TISSDB_DIR}/common/document.cpp"
    "${MEMORA_TISSDB_DIR}/common/ntriples.cpp"
    "${MEMORA_TISSDB_DIR}/common/rdf.cpp"
    "${MEMORA_TISSDB_DIR}/common/schema_validator.cpp"
    "${MEMORA_TISSDB_DIR}/common/serialization.cpp"
    "${MEMORA_TISSDB_DIR}/crypto/kms.cpp"
    "${MEMORA_TISSDB_DIR}/json/json.cpp"
    "${MEMORA_TISSDB_DIR}/query/executor.cpp"
    "${MEMORA_TISSDB_DIR}/query/executor_common.cpp"
    "${MEMORA_TISSDB_DIR}/query/executor_delete.cpp"
    "${MEMORA_TISSDB_DIR}/query/executor_insert.cpp"
    "${MEMORA_TISSDB_DIR}/query/executor_select.cpp"
    "${MEMORA_TISSDB_DIR}/query/executor_sparql.cpp"
    "${MEMORA_TISSDB_DIR}/query/executor_update.cpp"
    "${MEMORA_TISSDB_DIR}/query/join_algorithms.cpp"
    "${MEMORA_TISSDB_DIR}/query/parser.cpp"
    "${MEMORA_TISSDB_DIR}/query/sparql_parser.cpp"
    "${MEMORA_TISSDB_DIR}/storage/collection.cpp"
    "${MEMORA_TISSDB_DIR}/storage/database_manager.cpp"
    "${MEMORA_TISSDB_DIR}/storage/indexer.cpp"
    "${MEMORA_TISSDB_DIR}/storage/lsm_tree.cpp"
    "${MEMORA_TISSDB_DIR}/storage/memtable.cpp"
    "${MEMORA_TISSDB_DIR}/storage/native_b_tree.cpp"
    "${MEMORA_TISSDB_DIR}/storage/sstable.cpp"
    "${MEMORA_TISSDB_DIR}/storage/transaction_manager.cpp"
    "${MEMORA_TISSDB_DIR}/storage/triple_store.cpp"
    "${MEMORA_TISSDB_DIR}/storage/wal.cpp"
)

add_library(tissdb_embedded STATIC ${TISSDB_EMBEDDED_SOURCES})
target_include_directories(tissdb_embedded PUBLIC "${MEMORA_TISSDB_DIR}")
find_package(Threads REQUIRED)
target_link_libraries(tissdb_embedded PUBLIC Threads::Threads)
if(WIN32)
    target_link_libraries(tissdb_embedded PUBLIC ws2_32)
endif()

# ==============================================================================
# Quanta Memora Core Library (TissDBStore + TemplateLoader + TemplateGenerator)
# ==============================================================================
add_library(memora_core STATIC
    src/TissDBStore.cpp
    src/TemplateLoader.cpp
    src/TemplateGenerator.cpp
)
target_include_directories(memora_core PUBLIC src)
target_link_libraries(memora_core PUBLIC tissdb_embedded)

# ==============================================================================
# Executables
# ==============================================================================
add_executable(memora_tissdb_loader src/tissdb_loader_main.cpp)
target_link_libraries(memora_tissdb_loader PRIVATE memora_core)

add_executable(template_generator src/template_generator.cpp)
target_link_libraries(template_generator PRIVATE memora_core)

# CBT Applications
add_executable(thought_record_journal cbt_apps/thought_record_journal.cpp)
add_executable(mood_emotion_tracker cbt_apps/mood_emotion_tracker.cpp)
add_executable(cognitive_distortion_identifier cbt_apps/cognitive_distortion_identifier.cpp)

# Custom target to load SQL/templates.sql into data/tissdb
add_custom_target(load_tissdb_templates
    COMMAND $<TARGET_FILE:memora_tissdb_loader>
        --sql "${CMAKE_SOURCE_DIR}/SQL/templates.sql"
        --db-dir "${CMAKE_SOURCE_DIR}/data/tissdb"
        --verify
    DEPENDS memora_tissdb_loader "${CMAKE_SOURCE_DIR}/SQL/templates.sql"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    COMMENT "Loading SQL/templates.sql into TissDB (data/tissdb)"
)

# ==============================================================================
# Testing: Unit/BDD Tests and SORREL SDD Test Suite
# ==============================================================================
enable_testing()

add_executable(run_tests
    tests/test_framework.cpp
    tests/test_template_generator.cpp
)
target_include_directories(run_tests PRIVATE src tests)
target_link_libraries(run_tests PRIVATE memora_core)

add_test(
    NAME unit_template_generator
    COMMAND run_tests
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

# SORREL SDD Test Runner (modeled on quanta_lista and quanta_glia)
add_executable(memora_sdd_tests
    tests/sdd/sdd_runner.cpp
    tests/sdd/fact_utils.cpp
    tests/sdd/cards/MemoraCards.cpp
)
target_include_directories(memora_sdd_tests PRIVATE src tests/sdd)
target_link_libraries(memora_sdd_tests PRIVATE memora_core)

if(WIN32)
    add_test(
        NAME sdd_harness_selftest
        COMMAND powershell -ExecutionPolicy Bypass -File "${CMAKE_SOURCE_DIR}/tests/sdd/selftest/run_selftest.ps1" -Runner $<TARGET_FILE:memora_sdd_tests>
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    )
else()
    add_test(
        NAME sdd_harness_selftest
        COMMAND bash "${CMAKE_SOURCE_DIR}/tests/sdd/selftest/run_selftest.sh" $<TARGET_FILE:memora_sdd_tests>
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    )
endif()

add_test(
    NAME sdd_tissdb_and_templates
    COMMAND memora_sdd_tests
        "${CMAKE_SOURCE_DIR}/tests/sdd/facts/tissdb.facts"
        "${CMAKE_SOURCE_DIR}/tests/sdd/facts/templates.facts"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)
