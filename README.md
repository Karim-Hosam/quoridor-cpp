# Quoridor (CSE472s) — C++17 / Qt 6

Simple one-sprint layout. Keep it working; keep ownership clear.

## Build & run
```bash
cmake -S . -B build        # add -DCMAKE_PREFIX_PATH=<Qt folder> if Qt is not found
cmake --build build --config Release
ctest --test-dir build -C Release
```
Run `build/quoridor` (or `build/Release/quoridor` on VS) and `build/experiments`.

## Who edits what (to avoid conflicts)
**Rule:** edit only *your* files. Don't change shared files or other members' files unless the team agrees (coordinate in chat/PR). Don't rename public function signatures in `Rules.h` / `AI.h` / `GameState.h` — others call them.

| Member | Owns (edit these) | What to do |
|---|---|---|
| 1 | `src/rules/Rules.cpp`, `src/rules/Rules.h`, `tests/test_m1.cpp` | Legal pawn/wall moves, lazy path check, BFS + path cache (`PathFinder`) |
| 2 | `src/gui/BoardWidget.*`, `src/gui/MainWindow.*`, `tests/test_m2.cpp` | Draw board, handle clicks, menus/status/timer wiring |
| 3 | `src/ai/Easy.cpp`, `src/experiments/main.cpp`, `tests/test_m3.cpp` | `RandomPlayer`, `GreedyPlayer`, `Evaluator::evaluate`, experiments/CSV |
| 4 | `src/ai/Search.cpp`, `tests/test_m4.cpp` | Minimax + Hard `alphaBeta`/iterative deepening (uses M5/Evaluator via `AI.h`) |
| 5 | `src/ai/Speedup.cpp`, `tests/test_m5.cpp` | Zobrist hash, transposition table, move ordering, candidate walls |

**Shared (coordinate before editing):** `src/core/GameState.h`, `src/core/Stubs.h`, `src/ai/AI.h`, `src/ai/Factory.cpp`, `src/gui/GameController.*`, `src/main.cpp`, `CMakeLists.txt`.

## Notes
- Placeholders/stubs are intentional so everyone can build/run before parts are merged.
- `src/core/Stubs.h` is a temporary stand-in used by Rules; M1 can remove its use once rules work.
- Search for `TODO M1`..`TODO M5` for your tasks.
- Put branches/PRs per member (e.g. `member-1-rules`, ...).
