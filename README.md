# Quoridor

A C++17 implementation of Quoridor with a Qt 6 desktop interface, search-based AI opponents, and a command-line experiment runner.

## Project structure

| Path | Purpose |
| --- | --- |
| `src/core/GameState.h` | Board state, moves, and reversible move application |
| `src/core/SaveLoad.h`, `src/core/SaveLoad.cpp` | Text save/load format and validation |
| `src/rules/Rules.h`, `src/rules/Rules.cpp` | Move legality, pawn movement, wall placement, and shortest-path search |
| `src/ai/AI.h`, `src/ai/Factory.cpp` | AI interfaces, search data types, and player construction |
| `src/ai/Easy.cpp` | Random and greedy players, mobility, and position evaluation |
| `src/ai/Search.cpp` | Minimax and iterative-deepening alpha-beta search |
| `src/gui/` | Qt board rendering, game controls, and background AI execution |
| `src/experiments/main.cpp` | AI match simulations and search benchmarks |
| `tests/` | CTest targets covering game rules, AI strategies, search, and the GUI |

## AI levels

- **Easy**: random legal move (`RandomPlayer`).
- **Greedy** (experiment-only): pawn move minimizing shortest-path distance to the goal, with a repeat-visit tie-breaker.
- **Medium**: fixed-depth-3 minimax using the shared evaluation function.
- **Hard**: iterative-deepening alpha-beta, full legal move generation, principal-variation re-search, and the shared evaluation function (`Evaluator::evaluate`).

Easy, Medium, and Hard are selectable in Human vs Computer mode; Greedy is kept as an extra opponent for the strength experiment.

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

This produces the 50-game matchups (including Hard vs. Easy/Random and Hard vs. Greedy), the 20-position pruning comparison, and the iterative-deepening results. Increase the final argument to `8` to use eight workers. Charts are regenerated from the CSV with `python3 results/make_charts.py` (requires matplotlib).

## Experiments and strength

Results are from `results/course-experiments-50games.csv`: 50 games per pairing with alternating sides, seeded 4-ply random openings, a 2000 ms move budget, and 0 illegal moves.

### Win rates

| Pairing | Games | First wins | Second wins | Draws | Avg turns | Illegal |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Easy (Random) vs Greedy | 50 | 0 | 50 | 0 | 17.74 | 0 |
| Easy (Random) vs Medium | 50 | 0 | 50 | 0 | 29.74 | 0 |
| Easy (Random) vs Hard | 50 | 0 | 50 | 0 | 30.78 | 0 |
| Greedy vs Medium | 50 | 13 | 37 | 0 | 36.36 | 0 |
| Greedy vs Hard | 50 | 14 | 36 | 0 | 36.58 | 0 |
| Medium vs Hard | 50 | 16 | 33 | 1 | 58.18 | 0 |

Strength targets (§3.5, 50 games with alternating sides):

| Target | Required | Actual | Met |
| --- | ---: | ---: | --- |
| Hard vs Random (Easy) | >= 90% | 50/50 (100%) | Yes |
| Hard vs Greedy | >= 70% | 36/50 (72%) | Yes |

![Win rates per pairing](results/win-rates.png)

### Pruning

Average nodes searched per move on 20 sampled positions at the same depth (3), comparing plain minimax with alpha-beta:

| Search | Total nodes (20 positions) | Average nodes per position |
| --- | ---: | ---: |
| Minimax (no alpha-beta) | 20,372,666 | 1,018,633 |
| Alpha-beta | 250,497 | 12,525 |

Average node savings: **98.77%**.

![Minimax vs alpha-beta nodes](results/pruning-nodes.png)

### Iterative deepening

With a 2000 ms move budget over the same 20 positions, Hard completed an average depth of **3.95** (range 3 to 4).

![Average Hard iterative-deepening depth](results/hard-depth.png)

### Discussion

The 98.77% node reduction at depth 3 is much larger than the playing-strength gap: alpha-beta makes the same depth far cheaper, yet at 2000 ms Hard only reaches about depth 4 because full legal move generation yields up to 131 moves per node (including a shortest-path check for every candidate wall). Hard beats Random in every game and Greedy in 72%, just above the 70% target, while beating depth-3 Medium in 33 of 50 games (66%) with one draw and notably longer games (58.18 average turns), suggesting occasional repetition/wall shuffling. Hard's GUI budget is 1800 ms (within the 2-second limit) to leave room for Qt event handling. Improvements we would pursue next are path-aware move ordering, a transposition table, and faster wall-legality checks; the preliminary single-optimization trials below are too small and short to guide that choice.

## Search optimization experiments

Each optional optimization was tested by itself against a control with all four disabled. Tests used 8 games per variant (4 opening seeds, sides swapped), a 200 ms move budget, and 8 workers; no illegal moves occurred.

| Optimization enabled alone | Wins | Losses | Draws |
| --- | ---: | ---: | ---: |
| Candidate-wall selection | 2 | 6 | 0 |
| Late-move reductions | 3 | 5 | 0 |
| Transposition table | 4 | 4 | 0 |
| Move ordering | 4 | 4 | 0 |

These small samples are preliminary and do not establish that any optimization reduces playing strength. The final Hard implementation omits them to keep the search simple and complete.

## Bonus features

### Undo / redo

`GameController` keeps a full move history and a redo stack. Use **Pause AI** before stepping through history, then **Undo** / **Redo** to move backward or forward one ply. Undo and redo invalidate any pending AI calculation and clear the redo stack when a new move is played. They are unavailable while an AI move is in flight.

### Save / load

`SaveLoad::saveGame` and `SaveLoad::loadGame` use a validated text format containing the turn, pawn positions, remaining walls, and horizontal/vertical wall anchors. Invalid files are rejected without changing the current game. **Save…** and **Load…** use file dialogs, and loading resets move history while preserving the loaded position.
