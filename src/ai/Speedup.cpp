// MEMBER 5: hashing, transposition table, move ordering, candidate walls.
// Edit only this file for M5 work.
#include "AI.h"
#include "rules/Rules.h"

std::uint64_t Zobrist::hash(const GameState& s) {
    // TODO M5: XOR random keys for pawns, walls, walls left and turn.
    (void)s;
    return 0;
}

std::optional<TTEntry> TranspositionTable::probe(std::uint64_t key) const {
    // TODO M5: return the entry only if its key matches.
    (void)key;
    return std::nullopt;
}

void TranspositionTable::store(const TTEntry& e) {
    // TODO M5: index by key; choose a replacement rule.
    (void)e;
}

void MoveOrderer::order(const GameState& s, std::vector<Move>& moves, std::optional<Move> tableMove, int ply) {
    // TODO M5: table move, killers, history, path-based guess.
    (void)s; (void)moves; (void)tableMove; (void)ply;
}

void MoveOrderer::recordCutoff(const Move& m, int depth, int ply) {
    // TODO M5: update killers and history.
    (void)m; (void)depth; (void)ply;
}

std::vector<Move> CandidateWalls::generate(const GameState& s) {
    // TODO M5: legal walls near pawns, existing walls and shortest paths.
    return Rules::wallMoves(s);
}
