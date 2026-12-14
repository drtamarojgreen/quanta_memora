# Quanta Memora - SORREL SDD Test Suite

This directory configures **Specification-by-Data (SORREL SDD)** tests for `quanta_memora`, combining the isolated scenario harness and self-test discipline from `quanta_lista` with the bypass review and checkins/checkouts auditing from `quanta_glia`.

## Layout
- `sdd.h`: `Sorrel::Sdd::Context` and `SDD_CARD(name)` registration macro.
- `fact_utils.h` / `fact_utils.cpp`: Parser for `.facts` scenarios (`Situation:`, `Scenario:`, `Spec:`, `Card:`, `Timeout:`, `Is`, `Expect`) and `bypass.facts`.
- `sdd_runner.cpp`: Cross-platform isolated scenario runner (POSIX `fork`/`pipe`/`alarm` and Windows `CreateProcess` with timeout & crash detection).
- `cards/MemoraCards.cpp`: Registered SDD cards verifying TissDB SQL script loading, WAL persistence, TissQL querying, template substitution, project generation, and end-to-end compilation of the generated SDD test configuration template.
- `facts/tissdb.facts`: TissDB storage & SQL script scenarios.
- `facts/templates.facts`: Template generator & SDD scaffolding scenarios.
- `facts/environment.facts`: Environment metadata facts.
- `facts/bypass.facts`: Bypass review ledger (invalid entries halt execution with exit code 2).
- `selftest/run_selftest.{sh,ps1}`: Proves the SDD harness can detect failures, crashes, segfaults, hangs, exceptions, early exits, unused facts, unevaluated expectations, missing specs, and invalid bypass files.
- `sorrel_checkins.md` / `sorrel_checkouts.md`: Planned vs. empirically verified SDD work logs.

## Running
```bash
# Windows PowerShell
powershell -ExecutionPolicy Bypass -File tests/sdd/run_sdd_suite.ps1

# Linux / macOS / Git Bash
bash tests/sdd/run_sdd_suite.sh

# Or via CMake / CTest
cmake -S . -B build
cmake --build build --target memora_sdd_tests
ctest --test-dir build --output-on-failure
```
