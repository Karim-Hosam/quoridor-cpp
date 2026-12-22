#pragma once
// SHARED
#include "core/GameState.h"
#include <chrono>
#include <cstdint>
#include <memory>

using Clock = std::chrono::steady_clock;
struct SearchStats { long long nodes = 0; int depth = 0; };
struct Player {
    virtual ~Player() = default;
    // history: earlier positions of this game. Return before the deadline.
    virtual Move chooseMove(GameState s, const std::vector<GameState>& history, Clock::time_point deadline) = 0;
};
enum class Level { Random, Easy, Medium, Hard };
std::unique_ptr<Player> makePlayer(Level level);
