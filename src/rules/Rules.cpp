// MEMBER 1: rules, legality, and pathfinding.
// Edit only this file (and Rules.h) for M1 work.
#include "Rules.h"
#include "core/Stubs.h"
#include <algorithm>
#include <cstdlib>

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

Path PathFinder::shortestPath(const GameState& s, int player) {
    // TODO M1: BFS ignoring the other pawn. Reuse s.paths[player] if it starts at the pawn and is not cut;
    // if the pawn moved to its second cell, drop the first. Else recompute and store. undo() restores it.
    (void)s; (void)player;
    return {};
}

int PathFinder::distance(const GameState& s, int player) {
    Path p = shortestPath(s, player);
    if (!p.empty()) return static_cast<int>(p.size()) - 1;
    return std::abs(s.row[player] - GameState::goalRow(player));   // stand-in until BFS exists
}
