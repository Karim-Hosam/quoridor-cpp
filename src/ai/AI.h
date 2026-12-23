#pragma once
// Player interfaces and search helpers.
#include "core/GameState.h"
#include <chrono>
#include <memory>
#include <random>
#include <vector>

using Clock = std::chrono::steady_clock;
struct SearchStats { long long nodes = 0, iterationNodes = 0; int depth = 0; };

struct Player {
    virtual ~Player() = default;
    // history: earlier positions of this game. Return before the deadline.
    virtual Move chooseMove(GameState s, const std::vector<GameState>& history, Clock::time_point deadline) = 0;
};
enum class Level { Easy, Medium, Hard, Greedy };
std::unique_ptr<Player> makePlayer(Level level);

namespace Evaluator {
constexpr int WIN = 1000000;
int evaluate(const GameState& s, int player);   // higher is better for player
}

// ---- Player types ----
struct RandomPlayer : Player {
    Move chooseMove(GameState, const std::vector<GameState>&, Clock::time_point) override;
    std::mt19937 rng{std::random_device{}()};
};
struct GreedyPlayer : Player {
    Move chooseMove(GameState, const std::vector<GameState>&, Clock::time_point) override;
};
struct MinimaxPlayer : Player {
    Move chooseMove(GameState, const std::vector<GameState>&, Clock::time_point) override;
    SearchStats stats;
    int depth = 3;
};
struct HardPlayer : Player {
    Move chooseMove(GameState, const std::vector<GameState>&, Clock::time_point) override;
    SearchStats stats;
    int maxDepth = 64;
private:
    int alphaBeta(GameState& s, int depth, int ply, int alpha, int beta, Clock::time_point deadline);
};
