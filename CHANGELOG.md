# Changelog

All notable changes to this project will be documented in this file.

## [1.0.0] - 2026-12-12

### Added
- Menu-driven C11 Inverted Search index supporting Create, Display, Search, Update/Restore, and Save database operations across 27 hash buckets (`0–25` for `a–z`, `26` for non-alphabetic tokens).
- Input file validation (`Flist` deduplication, existence, and empty-file checks).
- Cross-platform `makefile` (`-Wall -Wextra -std=c11`) and illustrated `README.md` with Mermaid charts and diagrams.

### Fixed
- Implemented the declared `hash_function(const char *word)` helper with `(unsigned char)`-safe `tolower` handling and removed duplicated hash-index calculations across `main.c`, `create_database.c`, and `save_db.c`.
- Added cross-platform screen clear (`cls` on Windows, `clear` on POSIX) and removed unused POSIX-only headers from `inverted_search.h`.
- Increased `FNAME_SIZE` and `WORD_SIZE` from `15` to `64` with bounded `scanf`/`fscanf`/`snprintf` calls and `EOF`-safe input buffer flushing.
- Added bounds checks on restored bucket indices (`0..26`) and `fscanf` return counts in `update_db.c`, plus NULL-safe `strrchr` extension parsing in `save_db.c`.
- Silenced unused parameter warning in `read_datafile` and removed stale precompiled `a.out`.
