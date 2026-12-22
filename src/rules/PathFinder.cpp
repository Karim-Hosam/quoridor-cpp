// MEMBER 1
#include "Rules.h"
#include <cstdlib>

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
