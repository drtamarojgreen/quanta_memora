# Sorrel Checkins (Planned or Deferred Work)

## [2026-12-14] TissDB & SORREL SDD Integration
- [x] Configure `scripts/install_tissdb.ps1`, `scripts/install_tissdb.sh`, and `CMakeLists.txt` to install and build TissDB from `drtamarojgreen/quanta_tissu`.
- [x] Implement embedded `TissDBStore` and TissQL-backed `TemplateLoader`.
- [x] Store all project templates in TissDB via `SQL/templates.sql` (plus synced `SQL/schema.sql` and `SQL/data.sql`).
- [x] Add SORREL SDD test configuration templates (`sdd/*`) to TissDB and wire them into `TemplateGenerator`.
- [x] Configure SORREL SDD test suite for `quanta_memora` (`tests/sdd/`) with harness self-tests.
- [ ] Add SDD cards covering the CBT applications (`thought_record_journal`, `mood_emotion_tracker`, `cognitive_distortion_identifier`).
