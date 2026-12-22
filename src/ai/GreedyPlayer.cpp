// MEMBER 3
#include "Players.h"
#include "rules/Rules.h"

Move GreedyPlayer::chooseMove(GameState s, const std::vector<GameState>&, Clock::time_point) {
    // TODO M3: pawn move with the smallest PathFinder::distance afterwards.
    return Rules::legalMoves(s).front();
}
