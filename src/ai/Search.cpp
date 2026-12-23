// Minimax and iterative-deepening alpha-beta search.
#include "AI.h"
#include "rules/Rules.h"
#include <algorithm>
#include <vector>

namespace {

constexpr int INF = Evaluator::WIN + 100000;
constexpr int MATE_THRESHOLD = Evaluator::WIN - 1000;

struct SearchTimeout {};

struct UndoGuard {
    GameState& s;
    Undo u;
    ~UndoGuard() { s.undo(u); }
};

int terminalScoreFor(int winner, int viewer, int ply) {
    return winner == viewer ? (Evaluator::WIN - ply) : -(Evaluator::WIN - ply);
}

bool samePosition(const GameState& left, const GameState& right) {
    if (left.turn != right.turn ||
        left.wallsLeft[0] != right.wallsLeft[0] ||
        left.wallsLeft[1] != right.wallsLeft[1] ||
        left.row[0] != right.row[0] || left.row[1] != right.row[1] ||
        left.col[0] != right.col[0] || left.col[1] != right.col[1])
        return false;

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            if (left.hWalls[row][col] != right.hWalls[row][col] ||
                left.vWalls[row][col] != right.vWalls[row][col])
                return false;
        }
    }
    return true;
}

int countRepeats(const std::vector<GameState>& history, const GameState& position) {
    return static_cast<int>(std::count_if(history.begin(), history.end(),
                                          [&](const GameState& previous) {
                                              return samePosition(previous, position);
                                          }));
}

int minimax(GameState& s, int depth, int ply, int rootPlayer, long long& nodes) {
    ++nodes;
    const int winner = s.winner();
    if (winner >= 0) {
        return terminalScoreFor(winner, rootPlayer, ply);
    }
    if (depth <= 0) {
        return Evaluator::evaluate(s, rootPlayer);
    }

    auto moves = Rules::legalMoves(s);
    if (moves.empty()) {
        return Evaluator::evaluate(s, rootPlayer);
    }

    const bool maximizing = (s.turn == rootPlayer);
    int best = maximizing ? -INF : INF;

    for (const Move& m : moves) {
        UndoGuard guard{s, s.apply(m)};
        const int score = minimax(s, depth - 1, ply + 1, rootPlayer, nodes);
        if (maximizing) {
            if (score > best) best = score;
        } else {
            if (score < best) best = score;
        }
    }
    return best;
}

} // namespace

Move MinimaxPlayer::chooseMove(GameState s, const std::vector<GameState>&, Clock::time_point) {
    stats = SearchStats{};
    if (s.winner() >= 0) return Move{};
    const int rootPlayer = s.turn;
    auto moves = Rules::legalMoves(s);
    if (moves.empty()) return Move{};

    const int searchDepth = std::max(0, depth);
    stats.depth = searchDepth;
    ++stats.nodes;

    if (searchDepth == 0) {
        stats.iterationNodes = stats.nodes;
        return moves.front();
    }

    Move bestMove = moves.front();
    int bestScore = -INF;

    for (const Move& m : moves) {
        UndoGuard guard{s, s.apply(m)};
        const int score = minimax(s, searchDepth - 1, 1, rootPlayer, stats.nodes);
        if (score > bestScore) {
            bestScore = score;
            bestMove = m;
        }
    }
    stats.iterationNodes = stats.nodes;
    return bestMove;
}

Move HardPlayer::chooseMove(GameState s, const std::vector<GameState>& history, Clock::time_point deadline) {
    stats = SearchStats{};
    if (s.winner() >= 0) return Move{};

    auto rootMoves = Rules::legalMoves(s);
    if (rootMoves.empty()) return Move{};
    if (rootMoves.size() == 1) {
        stats.depth = 1;
        stats.nodes = 1;
        return rootMoves.front();
    }

    Move bestMove = rootMoves.front();
    const int limitDepth = std::max(1, std::min(maxDepth, 63));

    for (int d = 1; d <= limitDepth; ++d) {
        if (Clock::now() >= deadline) break;

        try {
            const long long iterationStartNodes = stats.nodes;
            ++stats.nodes;

            int alpha = -INF;
            const int beta = INF;
            Move iterBestMove = rootMoves.front();
            int iterBestScore = -INF;

            for (std::size_t i = 0; i < rootMoves.size(); ++i) {
                if (Clock::now() >= deadline) {
                    throw SearchTimeout{};
                }

                const Move& m = rootMoves[i];
                int score;
                {
                    UndoGuard guard{s, s.apply(m)};
                    int penalty = 0;
                    if (!history.empty()) {
                        const int repeats = countRepeats(history, s);
                        if (repeats > 0) {
                            penalty = 50 * std::min(repeats, 4);
                        }
                    }

                    int rawScore;
                    if (i == 0) {
                        rawScore = -alphaBeta(s, d - 1, 1, -beta, -alpha, deadline);
                    } else {
                        const int searchAlpha = (penalty > 0 && alpha > -MATE_THRESHOLD && alpha < MATE_THRESHOLD)
                                                    ? std::min(alpha + penalty, MATE_THRESHOLD - 1)
                                                    : alpha;
                        rawScore = -alphaBeta(s, d - 1, 1, -searchAlpha - 1, -searchAlpha, deadline);
                        if (rawScore > searchAlpha && rawScore < beta) {
                            rawScore = -alphaBeta(s, d - 1, 1, -beta, -searchAlpha, deadline);
                        }
                    }

                    if (rawScore < MATE_THRESHOLD && rawScore > -MATE_THRESHOLD) {
                        score = rawScore - penalty;
                    } else {
                        score = rawScore;
                    }
                }

                if (score > iterBestScore) {
                    iterBestScore = score;
                    iterBestMove = m;
                }
                if (score > alpha) {
                    alpha = score;
                }
            }

            bestMove = iterBestMove;
            stats.depth = d;
            stats.iterationNodes = stats.nodes - iterationStartNodes;

            if (iterBestScore >= MATE_THRESHOLD) {
                break;
            }
        } catch (const SearchTimeout&) {
            break;
        }
    }

    return bestMove;
}

int HardPlayer::alphaBeta(GameState& s, int depth, int ply, int alpha, int beta, Clock::time_point deadline) {
    ++stats.nodes;
    if ((stats.nodes & 63) == 0 && Clock::now() >= deadline) {
        throw SearchTimeout{};
    }

    const int winner = s.winner();
    if (winner >= 0) {
        return terminalScoreFor(winner, s.turn, ply);
    }
    if (depth <= 0) {
        return Evaluator::evaluate(s, s.turn);
    }

    auto moves = Rules::legalMoves(s);
    if (moves.empty()) {
        return Evaluator::evaluate(s, s.turn);
    }

    int bestScore = -INF;

    for (std::size_t i = 0; i < moves.size(); ++i) {
        const Move& m = moves[i];
        int score;
        {
            UndoGuard guard{s, s.apply(m)};

            if (i == 0) {
                score = -alphaBeta(s, depth - 1, ply + 1, -beta, -alpha, deadline);
            } else {
                score = -alphaBeta(s, depth - 1, ply + 1, -alpha - 1, -alpha, deadline);
                if (score > alpha && score < beta) {
                    score = -alphaBeta(s, depth - 1, ply + 1, -beta, -alpha, deadline);
                }
            }
        }

        if (score > bestScore) bestScore = score;
        if (score > alpha) {
            alpha = score;
        }
        if (alpha >= beta) {
            break;
        }
    }

    return bestScore;
}
