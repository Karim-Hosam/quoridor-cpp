// MEMBER 4
#include "Evaluator.h"
#include "Players.h"
#include "rules/Rules.h"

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
