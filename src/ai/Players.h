#pragma once
#include "Player.h"
#include "Search.h"
#include <random>

struct RandomPlayer : Player {   // M3
    Move chooseMove(GameState, const std::vector<GameState>&, Clock::time_point) override;
    std::mt19937 rng{std::random_device{}()};
};
struct GreedyPlayer : Player {   // M3
    Move chooseMove(GameState, const std::vector<GameState>&, Clock::time_point) override;
};
struct MinimaxPlayer : Player {  // M4
    Move chooseMove(GameState, const std::vector<GameState>&, Clock::time_point) override;
    SearchStats stats;
    int depth = 3;
};
struct HardPlayer : Player {     // M4
    Move chooseMove(GameState, const std::vector<GameState>&, Clock::time_point) override;
    SearchStats stats;
    bool useTable = true, useCandidateWalls = true;
    int maxDepth = 64;
private:
    int alphaBeta(GameState& s, int depth, int ply, int alpha, int beta, Clock::time_point deadline);
    TranspositionTable table;
    MoveOrderer orderer;
};
