# Quoridor

A C++17 implementation of Quoridor with a Qt 6 desktop interface, search-based AI opponents, and a command-line experiment runner.

## Project structure

| Path | Purpose |
| --- | --- |
| `src/core/GameState.h` | Board state, moves, and reversible move application |
| `src/rules/Rules.h`, `src/rules/Rules.cpp` | Move legality, pawn movement, wall placement, and shortest-path search |
| `src/ai/AI.h`, `src/ai/Factory.cpp` | AI interfaces, search data types, and player construction |
| `src/ai/Easy.cpp` | Random and greedy players, mobility, and position evaluation |
| `src/ai/Search.cpp` | Minimax and iterative-deepening alpha-beta search |
| `src/gui/` | Qt board rendering, game controls, and background AI execution |
| `src/experiments/main.cpp` | AI match simulations and search benchmarks |
| `tests/` | CTest targets covering game rules, AI strategies, search, and the GUI |

Hard uses iterative-deepening alpha-beta, full legal move generation, principal-variation re-search, and the shared evaluation function.

## Requirements

- CMake 3.16 or later
- A C++17 compiler
- Qt 6 Widgets

## Build and test

```bash
cmake -S . -B build
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

If CMake cannot locate Qt 6, provide its installation prefix with `-DCMAKE_PREFIX_PATH=<Qt-prefix>`.

## Run

Launch the desktop application with `./build/quoridor` on Linux or `build/Release/quoridor.exe` on Windows. Choose **Computer vs Computer** to watch two selected AI levels play automatically. Run the experiment suite with:

```bash
./build/experiments [games-per-pairing] [move-budget-ms] [worker-count]
```

Defaults are `50` games per matchup, a `2000` ms move budget, and `8` workers. The runner covers all AI pairings, then compares minimax and alpha-beta node counts at depth 3 over 20 positions and reports Hard's average iterative-deepening depth. For lower CPU usage, run:

```bash
mkdir -p results
./build/experiments 50 2000 2 > results/course-experiments-50games.csv
```

This produces the 50-game matchups (including Hard vs. Random and Hard vs. Easy/Greedy), the 20-position pruning comparison, and the iterative-deepening results. Increase the final argument to `8` to use eight workers.

## Search optimization experiments

Each optional optimization was tested by itself against a control with all four disabled. Tests used 8 games per variant (4 opening seeds, sides swapped), a 200 ms move budget, and 8 workers; no illegal moves occurred.

| Optimization enabled alone | Wins | Losses | Draws |
| --- | ---: | ---: | ---: |
| Candidate-wall selection | 2 | 6 | 0 |
| Late-move reductions | 3 | 5 | 0 |
| Transposition table | 4 | 4 | 0 |
| Move ordering | 4 | 4 | 0 |

These small samples are preliminary and do not establish that any optimization reduces playing strength. The final Hard implementation omits them to keep the search simple and complete.
