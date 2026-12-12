# Security Policy

## Supported Versions

The latest commit on the `main` branch is actively maintained.

## Scope & Safety Notes

This is an offline C11 CLI inverted-index tool that reads local text files and writes plain-text `#index:word:...#` backup files.

- **Input & Memory Safety**: File names and word tokens are bounded (`64` bytes with width-limited `scanf`/`fscanf` and `snprintf`), restored hash bucket indices are validated within `[0, 26]`, and dynamic allocations check for `NULL`.

## Reporting a Vulnerability

If you discover a memory safety issue or parser bug, please report it via a private GitHub Security Advisory rather than disclosing exploit details publicly.
