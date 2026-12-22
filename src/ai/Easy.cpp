// MEMBER 3: random player, greedy player, and evaluation.
// Edit only this file for M3 AI work (and experiments/main.cpp).
#include "AI.h"
#include "rules/Rules.h"

int Evaluator::evaluate(const GameState& s, int player) {
    // TODO M3: distance difference, walls left, mobility; tune weights; wins are +/-WIN.
    (void)s; (void)player;
    return 0;
}

Move RandomPlayer::chooseMove(GameState s, const std::vector<GameState>&, Clock::time_point) {
    // TODO M3: uniformly random legal move, using rng.
    return Rules::legalMoves(s).front();
}

Move GreedyPlayer::chooseMove(GameState s, const std::vector<GameState>&, Clock::time_point) {
    // TODO M3: pawn move with the smallest PathFinder::distance afterwards.
    return Rules::legalMoves(s).front();
}
