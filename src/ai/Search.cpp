// MEMBER 4: minimax and hard (alpha-beta) search.
// Edit only this file for M4 work. Uses Evaluator + M5 speed-ups via AI.h.
#include "AI.h"
#include "rules/Rules.h"

Move MinimaxPlayer::chooseMove(GameState s, const std::vector<GameState>&, Clock::time_point) {
    // TODO M4: plain minimax to 'depth' with apply/undo. Count stats.nodes.
    return Rules::legalMoves(s).front();
}

Move HardPlayer::chooseMove(GameState s, const std::vector<GameState>& history, Clock::time_point deadline) {
    // TODO M4: iterative deepening up to maxDepth; keep the best move of the last finished depth.
    // Moves: pawnMoves + CandidateWalls::generate (or wallMoves). Fill stats; penalise repeats (Zobrist).
    (void)history; (void)deadline;
    return Rules::legalMoves(s).front();
}

int HardPlayer::alphaBeta(GameState& s, int depth, int ply, int alpha, int beta, Clock::time_point deadline) {
    // TODO M4: alpha-beta, then PVS and late move reductions. Stop at the deadline.
    // Use table (if useTable) and orderer.
    (void)s; (void)depth; (void)ply; (void)alpha; (void)beta; (void)deadline;
    return 0;
}
