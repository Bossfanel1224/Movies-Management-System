# Movie Watchlist Manager

A console-based movie watchlist manager written in C. Lets you browse a catalog of movies, search by keyword, and maintain two separate personal lists — **Watched** and **To Watch** — with persistent storage across sessions.

## Features

- Browse all movies from a local catalog (`movies.txt`)
- Case-insensitive search by title keyword
- Add a movie to your **Watched** or **To Watch** list
- Automatic cross-list transfer: adding a movie to one list removes it from the other
- View either list with full details
- Delete entries from either list
- Colored terminal output (ANSI escape codes via Windows Console API)
- Robust input handling: bounds-checked menu choices, stdin buffer clearing, format-string width limits to prevent buffer overflows

## Tech Stack

- **Language:** C (C99)
- **Platform:** Windows (uses `windows.h` for enabling ANSI colors in the console)
- **Storage:** Plain-text files, pipe-delimited (`title|description|duration`)
- **No external dependencies** — compiles with standard `gcc` or MSVC

## File Structure

```
.
├── Main.c          # Source code
├── movies.txt      # Movie catalog (you provide this)
├── watched.txt     # Auto-generated: your watched list
└── towatch.txt     # Auto-generated: your to-watch list
```

## `movies.txt` Format

One movie per line, fields separated by `|`:

```
The Matrix|A hacker discovers reality is a simulation.|136 min
Inception|A thief who steals corporate secrets through dream-sharing technology.|148 min
Interstellar|A team of explorers travel through a wormhole in space.|169 min
```

## Build & Run

### Windows (MinGW / gcc)
```bash
gcc Main.c -o manager.exe
manager.exe
```

### Windows (MSVC)
```bash
cl Main.c
Main.exe
```

> **Note:** This program uses the Windows Console API (`SetConsoleMode` with `ENABLE_VIRTUAL_TERMINAL_PROCESSING`) to enable ANSI colors. For Linux/macOS, remove the `enableColors()` call and the `#include <windows.h>` line.

## How It Works

The program loads up to 20 movies from `movies.txt` at startup. The main menu loops until the user quits, with options to:

1. **Browse** — display the full catalog
2. **Search** — filter by case-insensitive title keyword
3. **Add to Watched** / **Add to To Watch** — append a movie record to the corresponding text file; if the movie already exists in the other list, it's moved
4. **View** either list
5. **Delete** an entry from either list (file is rewritten without the deleted line)

## What I Learned Building This

- Structuring a C program around clear, single-responsibility functions
- File I/O patterns: line-by-line reading with `fgets`, formatted parsing with `sscanf`, rewriting files for deletes
- Defensive input handling — every `scanf` checked for return value and bounds, stdin buffer flushed between prompts
- Working with the Windows Console API to bring modern terminal features (colors, virtual terminal sequences) into a C99 program

## Possible Next Steps

- Cross-platform support (POSIX + Windows)
- Dynamic memory for unlimited movie count (currently capped at `MAX_MOVIES = 20`)
- Sorting options (by title, by duration)
- Ratings and watch dates per movie
- Optional binary storage for faster load on large catalogs

## License

MIT
