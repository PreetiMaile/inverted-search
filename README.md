![Inverted Search Banner](docs/images/project-banner.jpg)

# Inverted Search (C11 CLI)

A console-based **Inverted Index Search Engine** written in C11 that validates input `.txt` files, indexes every unique word into a **27-bucket chained hash table** (`Wlist *head[27]`), tracks per-file occurrence frequencies (`Ltable`), supports instant word search, and saves/restores the index to/from structured `.txt` backup files.

---

## Table of Contents

- [1. Project Title](#1-project-title)
- [2. Project Overview](#2-project-overview)
- [3. Key Features](#3-key-features)
- [4. Illustrations, Charts & Demonstrations](#4-illustrations-charts--demonstrations)
- [5. Technology Stack](#5-technology-stack)
- [6. Project Architecture](#6-project-architecture)
- [7. Project Folder Structure](#7-project-folder-structure)
- [8. Installation and Setup](#8-installation-and-setup)
- [9. How to Run](#9-how-to-run)
- [10. Usage Guide](#10-usage-guide)
- [11. Working Methodology](#11-working-methodology)
- [12. Testing](#12-testing)
- [13. Future Improvements](#13-future-improvements)
- [14. Author](#14-author)
- [15. License](#15-license)

---

## 1. Project Title

**Inverted Search** — Hash-Table Word Indexing & File Search Engine (`inverted-search`)

---

## 2. Project Overview

**Inverted Search** solves the problem of quickly locating which documents contain a given keyword—and how many times it appears in each document—without rescanning raw files on every query. Accepting input file names as command-line arguments, it validates existence, non-empty content, and uniqueness in a linked file list (`Flist`), then constructs a 27-bucket hash index (`a–z` mapped to buckets `0–25`, non-alphabetic tokens to bucket `26`) with chained word nodes (`Wlist`) and per-file occurrence nodes (`Ltable`).

---

## 3. Key Features

- **CLI File Validation (`file_validation_n_file_list`)**: Rejects missing files (`FILE_NOTAVAILABLE`), zero-byte files (`FILE_EMPTY`), and duplicate filenames (`REPEATATION`), storing valid files in `Flist`.
- **27-Bucket Hash Index (`hash_function`, `create_database`)**: Maps words by lowercase initial letter (`0–25` for `'a'–'z'`, `26` for digits/symbols) and chains colliding words via `Wlist` and file counts via `Ltable`.
- **Formatted Database Display (`display_database`)**: Prints a color-coded ASCII table of every indexed word, its `file_count`, and per-file `word_count` rows.
- **Fast Bucket Search (`search`)**: Computes the target word's hash bucket in $O(1)$ and traverses only that bucket's `Wlist` chain to display matching files and frequencies.
- **Database Save (`save_database`)**: Exports the entire hash index to a user-specified `.txt` file using `#index:word:file_count:file1:wc1:...:#` records.
- **Database Update & Restore (`update_database`)**: Detects `#`-prefixed backup files to restore/merge saved records without duplicates, or indexes newly supplied raw text files into the active hash table.

---

## 4. Illustrations, Charts & Demonstrations

### 27-Bucket Hash Table & Linked-List Architecture

![Inverted Search Hash Table Diagram](docs/images/hash-table-architecture.jpg)

### Hash Bucket Load Distribution (`file1.txt` + `file2.txt`)

Indexing the bundled `file1.txt` and `file2.txt` produces **12 unique words** across **8 active hash buckets**:

```mermaid
xychart-beta
    title "Unique Words per Active Hash Bucket (file1.txt + file2.txt)"
    x-axis ["[0] a", "[3] d", "[5] f", "[6] g", "[7] h", "[12] m", "[24] y", "[26] ?"]
    y-axis "Unique Words" 0 --> 5
    bar [2, 1, 1, 1, 4, 1, 1, 1]
```

### Word Occurrence Frequency Chart (`file1.txt` + `file2.txt`)

```mermaid
xychart-beta
    title "Total Word Occurrences Across Sample Corpus (16 Total Entries)"
    x-axis ["are", "you", "all", "doing", "?", "Good", "Hi", "How", "Morning", "fine", "hii", "how"]
    y-axis "Total Count" 0 --> 4
    bar [3, 3, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1]
```

### Sample Console Output

```text
                    INVERTED SEARCH DATABASE
========================================================================
| Word            | File Count | File Name           | Word Count |
========================================================================
| all             | 2          | file1.txt           | 1          |
|                 |            | file2.txt           | 1          |
------------------------------------------------------------------------
| are             | 2          | file1.txt           | 2          |
|                 |            | file2.txt           | 1          |
------------------------------------------------------------------------
...
Enter the word to search: are
Word 'are' is present in 2 file(s):
  In file : file1.txt       -> 2 time(s)
  In file : file2.txt       -> 1 time(s)
```

---

## 5. Technology Stack

| Category | Technology | Purpose |
| :--- | :--- | :--- |
| **Language** | C (`-std=c11`) | Linked lists, chained hash table, CLI menu |
| **Compiler** | GCC (`gcc`, verified with MinGW GCC 6.3.0) | Compilation and linking |
| **Build Automation** | GNU Make (`mingw32-make` / `make`) | Multi-file compilation via `makefile` |
| **Standard Libraries** | `stdio.h`, `stdlib.h`, `string.h`, `ctype.h`, `errno.h` | File I/O, heap allocation, string/character handling, `ENOENT` checks |
| **Terminal UI** | ANSI Escape Codes (`COLOR_*`, `TBL_*`) | Highlighted tables, prompts, and error output |

---

## 6. Project Architecture

```mermaid
flowchart TD
    CLI["main.c<br/>CLI Validation & Menu Loop"] --> Valid["file_validation.c<br/>isFileEmpty() & Flist Builder"]
    CLI --> Create["create_database.c<br/>hash_function() & read_datafile()"]
    Create --> Insert["insert_at_last.c<br/>Wlist & Ltable Allocation"]
    CLI --> Display["display_db.c<br/>Formatted Table Output"]
    CLI --> Search["search.c<br/>Bucket Lookup"]
    CLI --> Save["save_db.c<br/>Backup Serializer"]
    CLI --> Update["update_db.c<br/>Backup Restore & Raw File Merge"]
```

### Save & Restore Backup Sequence

```mermaid
sequenceDiagram
    actor User
    participant Main as main.c
    participant Save as save_db.c
    participant Update as update_db.c
    participant Backup as backup.txt

    User->>Main: 5. Save Database (backup.txt)
    Main->>Save: save_database(head)
    Save->>Backup: Write "#index:word:fc:file:wc:#" lines

    User->>Main: 4. Update Database (backup.txt)
    Main->>Update: update_database(head, &f_head)
    Update->>Backup: Detect '#' prefix -> parse records
    Update-->>Main: Merge Wlist/Ltable nodes & deduplicate Flist
```

---

## 7. Project Folder Structure

```text
inverted-search/
├── .gitignore                          # Excludes compiled binaries, object files, IDE/OS metadata
├── CHANGELOG.md                        # Version history and bug fixes
├── CONTRIBUTING.md                     # Contribution and build guidelines
├── LICENSE                             # MIT License
├── README.md                           # Project documentation with illustrations and charts
├── SECURITY.md                         # Security scope and reporting policy
├── create_database.c                   # Hash function, datafile word reader, count updater
├── display_db.c                        # Colorized ASCII table printer
├── docs/
│   └── images/
│       ├── hash-table-architecture.jpg # 27-bucket Wlist/Ltable diagram
│       └── project-banner.jpg          # Repository hero banner
├── file1.txt                           # Sample input text file 1
├── file2.txt                           # Sample input text file 2
├── file_validation.c                   # CLI file existence, emptiness, and duplicate checks
├── insert_at_last.c                    # Dynamic Wlist and Ltable node creation
├── inverted_search.h                   # Struct definitions (Flist, Wlist, Ltable), macros, prototypes
├── main.c                              # Entry point and interactive menu loop
├── makefile                            # Cross-platform GCC C11 build rules
├── save_db.c                           # Plain-text database serializer
├── search.c                            # Hash bucket word search
└── update_db.c                         # Backup restorer and raw file updater
```

---

## 8. Installation and Setup

### Prerequisites

- **C Compiler**: GCC (`gcc`) supporting C11
- **Build Tool**:
  - **Windows**: MinGW with `mingw32-make` (verified on MinGW GCC 6.3.0)
  - **Linux / macOS**: `make` and `gcc`

### Build Steps

1. **Clone the repository**:
   ```bash
   git clone https://github.com/PreetiMaile/inverted-search.git
   cd inverted-search
   ```

2. **Compile the executable**:
   - **Windows (PowerShell / CMD with MinGW)**:
     ```powershell
     mingw32-make
     ```
     Produces `inverted_search.exe`.
   - **Linux / macOS**:
     ```bash
     make
     ```
     Produces `inverted_search`.

3. **Environment Variables & Configuration**:
   - No `.env` file, API keys, or external database server is required.

---

## 9. How to Run

Pass one or more non-empty text files as command-line arguments:

- **Windows**:
  ```powershell
  .\inverted_search.exe file1.txt file2.txt
  ```
- **Linux / macOS**:
  ```bash
  ./inverted_search file1.txt file2.txt
  ```

Clean build artifacts with `mingw32-make clean` (Windows) or `make clean` (Linux/macOS).

---

## 10. Usage Guide

| Option | Action | Description |
| :---: | :--- | :--- |
| `1` | **Create Database** | Indexes all validated files from `Flist` into `head[27]` (run once per initial list) |
| `2` | **Display Database** | Prints all indexed words, file counts, filenames, and word counts |
| `3` | **Search Database** | Prompts for a word, hashes its first character, and displays matching files/counts |
| `4` | **Update Database** | Restores a `#`-formatted `.txt` backup file or indexes a new raw `.txt` file |
| `5` | **Save Database** | Saves the current hash index to a `.txt` backup file |
| `6` | **Exit** | Terminates the application |

---

## 11. Working Methodology

1. **Argument Validation**: `file_validation_n_file_list()` iterates `argv[1..]` and verifies each file with `isFileEmpty()` (`fopen` + `fseek`/`ftell`), appending unique valid files to `Flist`.
2. **Indexing**: `create_database()` scans each file word-by-word (`fscanf("%63s")`), maps `word[0]` via `hash_function()` to bucket `0–26`, and either increments an existing `Ltable` (`update_word_count`) or inserts a new `Wlist` node (`insert_at_last`).
3. **Querying**: `search()` receives `head[hash_function(word)]` and matches `strcmp(head->word, word)` in the bucket chain.
4. **Persistence**: `save_database()` serializes each record as `#<bucket>:<word>:<file_count>:<file1>:<wc1>:...:#`, and `update_database()` parses that format back into `head[0..26]` and `Flist`.

---

## 12. Testing

Verified with strict compilation and an end-to-end piped session exercising Create, Display, Search, Save, and Exit:

```powershell
mingw32-make clean
mingw32-make
"1`n2`n3`nare`n5`nbackup_test.txt`n6" | .\inverted_search.exe file1.txt file2.txt
```

Observed results:
- `0` compiler warnings under `gcc -Wall -Wextra -std=c11`.
- Indexed `12` unique words from `file1.txt` and `file2.txt`.
- Search for `are` returned `file1.txt -> 2 time(s)` and `file2.txt -> 1 time(s)`.
- Saved `backup_test.txt` with all 12 formatted `#index:word:fc:...#` lines.

---

## 13. Future Improvements

- Strip trailing punctuation from words (e.g., separating `?` or `,` from adjacent words) and offer an optional case-insensitive search mode.
- Add free routines on exit (`free_database` and `free_flist`) for clean Valgrind/ASan memory profiles.
- Prompt before overwriting an existing `.txt` file in `save_database()`.
- Add an automated C test suite and GitHub Actions CI build.

---

## 14. Author

**Mahesh Sindam**

*(Original source header comments in `main.c` are preserved as provided.)*

---

## 15. License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for full details.
