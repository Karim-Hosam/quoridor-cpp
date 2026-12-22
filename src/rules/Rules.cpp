// MEMBER 1
#include "Rules.h"
#include "core/Stubs.h"
#include <algorithm>

std::vector<Move> Rules::pawnMoves(const GameState& s) {
    // TODO M1: walls block steps; no shared square; straight jump; diagonal if the jump is blocked.
    return stubPawnMoves(s);   // replace
}
std::vector<Move> Rules::wallMoves(const GameState& s) {
    // TODO M1: walls left; no overlap or crossing; both players keep a path.
    // Lazy check: a wall that does not cut a cached path needs no BFS for that player.
    (void)s;
    return {};
}
std::vector<Move> Rules::legalMoves(const GameState& s) {
    auto moves = pawnMoves(s);
    for (const Move& m : wallMoves(s)) moves.push_back(m);
    return moves;
}
bool Rules::isLegal(const GameState& s, const Move& m) {
    auto all = legalMoves(s);
    return std::find(all.begin(), all.end(), m) != all.end();
}
