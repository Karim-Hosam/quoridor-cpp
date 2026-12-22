#pragma once
#include "core/GameState.h"
namespace Evaluator {
constexpr int WIN = 1000000;
int evaluate(const GameState& s, int player);   // higher is better for player
}
