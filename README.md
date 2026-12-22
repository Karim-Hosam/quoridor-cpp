# Quoridor (CSE472s)
C++17, Qt 6 Widgets, CMake 3.16+.

    cmake -S . -B build        # add -DCMAKE_PREFIX_PATH=<Qt folder> if Qt is not found
    cmake --build build --config Release
    ctest --test-dir build -C Release

Run `build/quoridor` (or `build/experiments`); with Visual Studio they are in `build/Release/`.

| Member | Area | Files |
|---|---|---|
| 1 | Rules, lazy BFS | rules/* |
| 2 | GUI | gui/BoardWidget, gui/MainWindow |
| 3 | Random, greedy, evaluation, experiments | ai/RandomPlayer, GreedyPlayer, Evaluator; experiments/ |
| 4 | Minimax and Hard search | ai/MinimaxPlayer, HardPlayer |
| 5 | Speed-ups | ai/Zobrist, TranspositionTable, MoveOrderer, CandidateWalls |

`src/core`, `ai/Player.h`, `ai/Factory.cpp`, `gui/GameController` and `src/main.cpp` are shared.
Each member also owns `tests/test_mN.cpp`. Keep public signatures; search for `TODO MN`.
Placeholders let everyone work at once; real behaviour appears as parts are merged.
