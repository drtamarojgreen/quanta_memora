# Sorrel Checkouts (Completed and Verified Work)

## [2026-12-14] TissDB Template Store & SORREL SDD Harness
- **Capability**: Installed and embedded TissDB (from `drtamarojgreen/quanta_tissu`), stored all 34 templates (including 14 SORREL SDD test configuration templates) in `SQL/templates.sql`, and configured the cross-platform SORREL SDD test suite for `quanta_memora`.
- **Artifacts**:
  - `.gitignore`, `CMakeLists.txt`, `build_all.cpp`
  - `scripts/install_tissdb.ps1`, `scripts/install_tissdb.sh`
  - `src/TissDBStore.{h,cpp}`, `src/TemplateLoader.{h,cpp}`, `src/TemplateGenerator.{h,cpp}`, `src/template_generator.cpp`, `src/tissdb_loader_main.cpp`
  - `SQL/schema.sql`, `SQL/data.sql`, `SQL/templates.sql`
  - `tests/sdd/sdd.h`, `tests/sdd/fact_utils.{h,cpp}`, `tests/sdd/sdd_runner.cpp`, `tests/sdd/cards/MemoraCards.cpp`, `tests/sdd/facts/{tissdb,templates,environment,bypass}.facts`, `tests/sdd/selftest/run_selftest.{sh,ps1}`, `tests/sdd/run_sdd_suite.{sh,ps1}`, `tests/sdd/README.md`
  - `tests/test_template_generator.cpp`
- **Observations**:
  - `memora_tissdb_loader --sql SQL/templates.sql --db-dir data/tissdb --verify`: `41` SQL statements executed, `36` templates stored and verified (`16` category `sdd` templates, including cross-platform `run_sdd_suite.{sh,ps1}` and Windows/Linux `Makefile` / `sdd/Makefile`).
  - `scripts/install_tissdb.py --build --load-sql --with-tests`: exit `0`.
  - `unit_template_generator`: `17` passed, `0` failed (`0.66 s`).
  - `sdd_harness_selftest`: `22` failure-detection self-test checks passed, exit `0` (`4.43 s`).
  - `sdd_tissdb_and_templates`: `15` passed, `0` failed of `15` scenarios (`8.38 s`), including compiling and executing a generated SORREL SDD project (`CompileExitCode = 0`, `RunExitCode = 0`).
  - `ctest --test-dir build --output-on-failure`: `3/3` suites passed (`100%`).
