// MEMBER 5
#include "Search.h"
void MoveOrderer::order(const GameState& s, std::vector<Move>& moves, std::optional<Move> tableMove, int ply) {
    // TODO M5: table move, killers, history, path-based guess.
    (void)s; (void)moves; (void)tableMove; (void)ply;
}
void MoveOrderer::recordCutoff(const Move& m, int depth, int ply) {
    // TODO M5: update killers and history.
    (void)m; (void)depth; (void)ply;
}
