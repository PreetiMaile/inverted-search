# Contributing to Inverted Search

Thank you for your interest in contributing to this project.

## Development Workflow

1. Fork the repository and create a feature branch from `main`:
   ```bash
   git checkout -b feat/your-feature-name
   ```
2. Build with strict C11 warnings enabled and confirm zero warnings:
   - Windows (MinGW): `mingw32-make clean && mingw32-make`
   - Linux / macOS: `make clean && make`
3. Test database creation, display, search, backup save, and database update/restore against `file1.txt` and `file2.txt`.
4. Do not commit compiled binaries (`*.o`, `*.exe`, `*.out`, `inverted_search`) or temporary backup files.
5. Follow [Conventional Commits](https://www.conventionalcommits.org/) for commit messages (`feat:`, `fix:`, `docs:`, `refactor:`).
