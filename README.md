# C Chess Engine — CS50 Final Project

A standalone chess engine written in **C** from scratch, implementing standard
chess rules, minimax with alpha-beta pruning, Zobrist hashing, Polyglot opening
book support, a TUI, and the Universal Chess Interface (UCI) protocol.

<!-- > **Video Demo:**  Add the demo video (not done yet) link here -->

---

## Overview

This project was built as my **CS50 Final Project**. The goal was to design and
implement a playable chess engine in C without relying on external chess
libraries—covering move validation, board state management, search heuristics,
and communication with external interfaces.

---

## Motivation

This project was motivated by my desire to beat one of my friends (1000 ELO) at
chess. Before starting it, I had no prior experience with chess engines or the
UCI protocol, and I only knew the basics—how the pieces move. I didn't know what
checkmate or castling were. Building this project taught me all of that, along
with C programming, data structures, algorithms, and how to organize a larger C
codebase.

Along the way, I regularly let my engine play against my friend, and after a few
weeks of development it was able to beat him. I'm still learning how to actually
play chess myself—at least not well enough yet to beat that friend.

## Key Features

- **Full Chess Rule Validation:** Pseudo-legal and legal move generation, pin
  detection, check validation, castling (including rook-capture rights
  tracking), _en passant_, and pawn promotion.
- **Game State & Draw Detection:** FEN parsing/export, threefold repetition
  tracking, the 50-move rule, and insufficient material detection.
- **Search Algorithm:** Minimax with Alpha-Beta pruning and a Transposition
  Table (TT) backed by Zobrist hashing to cache evaluated positions and prune
  redundant branches.
- **Positional Evaluation:** Material scoring combined with Piece-Square Tables
  (PSTs), including separate middlegame and endgame king heatmaps.
- **Opening Book Support:** Native support for Polyglot (`.bin`) opening books
  with Polyglot Zobrist hashing and weighted random move selection.
- **UCI Protocol & Tooling:** UCI support for connecting to external GUIs (such
  as [Lichess](https://lichess.org) via `lichess-bot` Python script), `perft`
  verification, and multi-move AI benchmarks.

---

## Development History & Architecture Milestones

### 1. Core Chess Rules and AI Logic

- Implemented pseudo-legal move generation, pin detection, and king check
  validation.
- Added legal move filtering (moves that do not leave the king in check).
- Built unit test suites (with assistance from GPT 5.6 Luna via VS Code Copilot)
  to cover piece movement and check edge cases.
- Implemented pawn promotion, _en passant_ captures, and castling.
- Implemented Minimax search, followed by Alpha-Beta pruning.
- Built a terminal user interface (TUI) for interactive play and debugging.

### 2. Move Execution, State Undo, and Game Rules

- Added move execution with state reporting (`MoveReport`) and make/unmake
  (`undo`) for tree traversal.
- Added position history tracking and draw detection (threefold repetition,
  50-move rule, insufficient material).
- Centralized state in `GameContext` and `BoardMetaData` (castling rights, _en
  passant_, game status).
- Added FEN parsing and serialization.
- Added a benchmark runner (`src/benchmark.c`) to measure search speed across
  multi-move runs.

### 3. Zobrist Hashing and Transposition Table

- Implemented 64-bit Zobrist hashing (incremental updates and side-to-move
  perspective).
- Integrated a Transposition Table (TT) into alpha-beta search with
  exact/alpha/beta bound flags.
- Added `PositionHistoryCounter` for fast repetition checks during search.

### 4. Evaluation Engine and Opening Book

- Added PSTs (including middlegame/endgame king tables), refined piece values,
  and check/repetition adjustments.
- Calibrated `INFINITY` (renamed `MATE_SCORE` later) bounds to avoid integer
  overflow in mate scores.
- Added Polyglot `.bin` opening book parsing (big-endian) and weighted random
  move selection.

### 5. Move Generation Optimization, Perft, and UCI Protocol

- Optimized move generation with shared `MoveList` pointers, direct attack
  checks, and stricter _en passant_ / king-capture validation.
- Added `perft` routines (`src/perft.c`) to verify move generation accuracy.
- Implemented UCI command handling (`src/uci.c`), `go` time-management logic and
  iterative deepening for practical AI play (tested primarily on
  [Lichess](https://lichess.org)).

### 6. Known Limitations & Future Improvements

- **UCI edge cases:** The UCI integration works in practice, though minor bugs
  can still appear in certain edge cases or time controls.
- **Unfinished GUI:** An experimental `raylib` GUI was started (currently only
  rendering the initial board) and paused to prioritize the core engine and UCI.
- **Roadmap:** Time management enhancement in UCI, multi-threaded search tuning,
  stronger heuristics/tablebases, bitboards, and PGN export.

---

## Project Structure

```text
├── src/                 # C implementation files (roles listed below)
├── include/             # Public headers and shared data structures
├── tests/               # CUnit test suites
├── pieces/              # Chess-piece PNGs (not included in the repo)
├── data/                # Binary opening-book files
├── output/              # Files generated while playing
├── bin/                 # Compiled executables
├── makefile             # Build, test, run, and format targets
├── .gitignore           # Excludes generated binaries, output, and temporary files
└── README.md            # Project documentation
```

### Source files (`src/`)

| File                    | Role                                                                                           |
| ----------------------- | ---------------------------------------------------------------------------------------------- |
| `benchmark.c`           | Runs timed search benchmarks on chess positions.                                               |
| `chessboard.c`          | Creates and updates the board, executes/undoes moves, and maintains board metadata and hashes. |
| `fen.c`                 | Parses and writes positions in FEN notation.                                                   |
| `game_status.c`         | Detects check, checkmate, stalemate, timeout, and draw conditions.                             |
| `graphical.c`           | Raylib board-rendering prototype.                                                              |
| `king_check.c`          | Finds attacked squares and checks whether a king is in check.                                  |
| `legal_move.c`          | Validates and generates legal moves.                                                           |
| `main.c`                | Entry point for the terminal chess game.                                                       |
| `minmax.c`              | Minimax/alpha-beta search and position evaluation.                                             |
| `move_check.c`          | Checks whether moves follow each piece's movement rules.                                       |
| `movelist.c`            | Creates, extends, and orders move lists.                                                       |
| `perft.c`               | Counts move-tree nodes for move-generation verification.                                       |
| `play_chess.c`          | Runs a game turn-by-turn and obtains human or AI moves.                                        |
| `polyglot.c`            | Reads Polyglot opening-book moves and selects a book move.                                     |
| `position_history.c`    | Counts repeated positions for threefold-repetition detection.                                  |
| `render_tui.c`          | Displays the board in the terminal.                                                            |
| `special_move.c`        | Handles castling, en passant, and pawn promotion checks.                                       |
| `transposition_table.c` | Implements Zobrist hashing and the search transposition table.                                 |
| `uci.c`                 | Implements the UCI protocol for chess GUIs.                                                    |
| `utils.c`               | Shared helpers for coordinates, moves, input, and piece/FEN conversion.                        |

### Headers (`include/`)

| File                    | Role                                                                      |
| ----------------------- | ------------------------------------------------------------------------- |
| `chessboard.h`          | Board, piece, coordinate, move-report, and board-metadata types and APIs. |
| `fen.h`                 | FEN parsing and serialization API.                                        |
| `game_context.h`        | Shared game context, including position history and clocks.               |
| `game_status.h`         | Game-status values and end-state detection API.                           |
| `king_check.h`          | Attack and check-detection API.                                           |
| `legal_move.h`          | Legal-move validation and generation API.                                 |
| `minmax.h`              | Search API and search-depth/mate-score settings.                          |
| `move_check.h`          | Piece movement-rule validation API.                                       |
| `movelist.h`            | Move and move-list types and operations.                                  |
| `perft.h`               | Perft node-counting API.                                                  |
| `piece_value.h`         | Piece values and positional evaluation tables.                            |
| `play_chess.h`          | Game loop and human/AI move-provider API.                                 |
| `polyglot.h`            | Opening-book lookup and Polyglot move-conversion API.                     |
| `polyglot_constants.h`  | Random constants used for Polyglot position hashing.                      |
| `position_history.h`    | Position-history counter and repetition-detection API.                    |
| `render_tui.h`          | Terminal board-rendering API.                                             |
| `special_move.h`        | Castling, en passant, and promotion API.                                  |
| `transposition_table.h` | Zobrist hash and transposition-table types and API.                       |
| `uci.h`                 | UCI command parameters and protocol API.                                  |
| `utils.h`               | Shared utility function declarations.                                     |

### Tests (`tests/`)

| File                     | Role                                                              |
| ------------------------ | ----------------------------------------------------------------- |
| `test_main.c`            | Initializes CUnit and registers all test suites.                  |
| `test_chessboard_move.c` | Tests move execution/undo and related board-state updates.        |
| `test_fen.c`             | Tests FEN parsing, serialization, validation, and file I/O.       |
| `test_game_status.c`     | Tests check, game endings, draw rules, repetition, and timeout.   |
| `test_king_check.c`      | Tests attacked squares and check detection.                       |
| `test_legal_move.c`      | Tests legal moves, including pins and moves that expose the king. |
| `test_move_check.c`      | Tests piece movement rules and geometric move validation.         |
| `test_special_move.c`    | Tests castling, en passant, pawn promotion, and board cloning.    |

### Resources and generated files

- `data/gm2001.bin` is a Polyglot opening book.
- `output/moves.txt` stores moves recorded by the terminal game.
- `bin/` contains the compiled `chessgame`, `uci`, `benchmark`, and `test`
  executables produced by the makefile.

---

## Build & Usage

### Prerequisites

- `gcc`
- `make`
- `libcunit` (required for `make test`)

### Build & Run Targets

```bash
# Compile only the TUI binary (without running it)
make bin/chessgame

# Build and run the TUI chess engine
make run

# Compile only the UCI binary (without running it)
make bin/uci

# Build and run the UCI engine
make uci

# Compile only the benchmark binary
make bin/benchmark

# Build and run the AI benchmark
make benchmark

# Compile only the test binary (without running it)
make bin/test

# Build and run the CUnit test suite
make test

# Clean generated binaries
make clean
```

---

## Acknowledgments

- **CS50 Staff** for the C, memory management, and algorithms foundations.
- **GPT 5.6 Luna (via VS Code Copilot)** for assistance generating unit test
  suites.
- **Gemini Web Interface** for brainstorming, explanations, and documentation
  review.
- **AI Assistants (Gemini & Copilot/GPT 5.6 Luna):** Used to help draft and
  refine this `README.md` (starting from an AI-generated outline). All technical
  claims and file descriptions were reviewed against the repository.
- [Chess.com](https://chess.com) for early visual reference of board layout and
  piece movement.
- [Duolingo Chess](https://www.duolingo.com/chess) for learning rules like
  checkmate and castling.
