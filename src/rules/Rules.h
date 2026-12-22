#pragma once
#include "core/GameState.h"
namespace Rules {
std::vector<Move> pawnMoves(const GameState& s);
std::vector<Move> wallMoves(const GameState& s);
std::vector<Move> legalMoves(const GameState& s);
bool isLegal(const GameState& s, const Move& m);
}
namespace PathFinder {
Path shortestPath(const GameState& s, int player);   // empty if none
int distance(const GameState& s, int player);
}
