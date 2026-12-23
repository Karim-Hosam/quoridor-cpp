#include "ai/AI.h"
#include "rules/Rules.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <future>
#include <iostream>
#include <random>
#include <vector>

namespace {
constexpr int TURN_CAP = 200;
constexpr int OPENING_PLIES = 4;
constexpr int PRUNING_POSITIONS = 20;
constexpr int PRUNING_DEPTH = 3;
const char* NAMES[] = {"random", "easy", "medium", "hard"};

struct GameResult {
    int winner = -1;
    int turns = 0;
    int illegal = 0;
};

struct PositionMetrics {
    long long minimaxNodes = 0;
    long long alphaBetaNodes = 0;
    int hardDepth = 0;
};

template <typename Work>
void parallelFor(int count, int workers, Work work) {
    const int workerCount = (std::min)(count, (std::max)(1, workers));
    std::vector<std::future<void>> tasks;
    tasks.reserve(workerCount);
    for (int worker = 0; worker < workerCount; ++worker) {
        tasks.push_back(std::async(std::launch::async, [&, worker] {
            for (int index = worker; index < count; index += workerCount)
                work(index);
        }));
    }
    for (auto& task : tasks) task.get();
}

void playOpening(GameState& state, std::vector<GameState>& history, unsigned seed) {
    std::mt19937 random(seed);
    for (int ply = 0; ply < OPENING_PLIES && state.winner() < 0; ++ply) {
        const auto moves = Rules::legalMoves(state);
        history.push_back(state);
        state.apply(moves[random() % moves.size()]);
    }
}

GameResult play(Player& player0, Player& player1, std::chrono::milliseconds budget, unsigned opening) {
    GameState state;
    std::vector<GameState> history;
    playOpening(state, history, opening);
    int turns = 0;
    for (; turns < TURN_CAP && state.winner() < 0; ++turns) {
        Player& player = state.turn == 0 ? player0 : player1;
        const Move move = player.chooseMove(state, history, Clock::now() + budget);
        if (!Rules::isLegal(state, move)) return {1 - state.turn, turns, 1};
        history.push_back(state);
        state.apply(move);
    }
    return {state.winner(), turns, 0};
}

std::unique_ptr<Player> makePlayerWithSeed(int level, unsigned seed) {
    auto player = makePlayer(static_cast<Level>(level));
    if (auto* random = dynamic_cast<RandomPlayer*>(player.get())) random->rng.seed(seed);
    return player;
}

std::vector<GameState> samplePositions(int count) {
    std::vector<GameState> positions;
    std::mt19937 random(7);
    while (static_cast<int>(positions.size()) < count) {
        GameState state;
        const int plies = 4 + static_cast<int>(random() % 12);
        for (int ply = 0; ply < plies && state.winner() < 0; ++ply) {
            const auto moves = Rules::legalMoves(state);
            state.apply(moves[random() % moves.size()]);
        }
        if (state.winner() < 0) positions.push_back(state);
    }
    return positions;
}
}

int main(int argc, char** argv) {
    const int games = (std::max)(0, argc > 1 ? std::atoi(argv[1]) : 50);
    const std::chrono::milliseconds budget((std::max)(0, argc > 2 ? std::atoi(argv[2]) : 2000));
    const int workers = (std::max)(1, argc > 3 ? std::atoi(argv[3]) : 8);

    std::cout << "level_a,level_b,games,wins_a,wins_b,draws,avg_turns,illegal\n";
    for (int a = 0; a < 4; ++a) {
        for (int b = a + 1; b < 4; ++b) {
            int winsA = 0;
            int winsB = 0;
            int draws = 0;
            int illegal = 0;
            long long totalTurns = 0;
            std::vector<GameResult> results(games);
            parallelFor(games, workers, [&](int game) {
                auto playerA = makePlayerWithSeed(a, static_cast<unsigned>(2 * game));
                auto playerB = makePlayerWithSeed(b, static_cast<unsigned>(2 * game + 1));
                const int sideA = game % 2;
                const unsigned opening = static_cast<unsigned>(game / 2);
                results[game] = sideA == 0 ? play(*playerA, *playerB, budget, opening)
                                           : play(*playerB, *playerA, budget, opening);
            });

            for (int game = 0; game < games; ++game) {
                const int sideA = game % 2;
                const GameResult& result = results[game];
                totalTurns += result.turns;
                illegal += result.illegal;
                if (result.winner < 0) ++draws;
                else if (result.winner == sideA) ++winsA;
                else ++winsB;
            }
            std::cout << NAMES[a] << ',' << NAMES[b] << ',' << games << ',' << winsA << ',' << winsB << ','
                      << draws << ',' << (games ? static_cast<double>(totalTurns) / games : 0.0) << ','
                      << illegal << '\n' << std::flush;
        }
    }

    const auto positions = samplePositions(PRUNING_POSITIONS);
    const std::vector<GameState> noHistory;
    const auto longDeadline = [] { return Clock::now() + std::chrono::seconds(60); };
    std::vector<PositionMetrics> metrics(positions.size());
    parallelFor(static_cast<int>(positions.size()), workers, [&](int index) {
        const GameState& position = positions[index];
        MinimaxPlayer minimax;
        minimax.depth = PRUNING_DEPTH;
        minimax.chooseMove(position, noHistory, longDeadline());

        HardPlayer alphaBeta;
        alphaBeta.maxDepth = PRUNING_DEPTH;
        alphaBeta.chooseMove(position, noHistory, longDeadline());

        HardPlayer timedHard;
        timedHard.chooseMove(position, noHistory, Clock::now() + budget);

        metrics[index] = {minimax.stats.iterationNodes, alphaBeta.stats.iterationNodes,
                          timedHard.stats.depth};
    });

    long long totalMinimaxNodes = 0;
    long long totalAlphaBetaNodes = 0;
    int totalHardDepth = 0;
    std::cout << "\nposition,minimax_nodes,alphabeta_nodes,pruning_percent,hard_completed_depth\n";
    for (std::size_t index = 0; index < metrics.size(); ++index) {
        const PositionMetrics& result = metrics[index];
        const double pruningPercent = result.minimaxNodes > 0
                                          ? 100.0 * (1.0 - static_cast<double>(result.alphaBetaNodes) /
                                                                result.minimaxNodes)
                                          : 0.0;
        totalMinimaxNodes += result.minimaxNodes;
        totalAlphaBetaNodes += result.alphaBetaNodes;
        totalHardDepth += result.hardDepth;
        std::cout << index << ',' << result.minimaxNodes << ',' << result.alphaBetaNodes << ','
                  << pruningPercent << ',' << result.hardDepth << '\n';
    }
    const double averagePruningPercent = totalMinimaxNodes > 0
                                             ? 100.0 * (1.0 - static_cast<double>(totalAlphaBetaNodes) /
                                                                   totalMinimaxNodes)
                                             : 0.0;
    std::cout << "\nmove_budget_ms,positions,avg_pruning_percent,avg_hard_depth\n"
              << budget.count() << ',' << metrics.size() << ',' << averagePruningPercent << ','
              << (metrics.empty() ? 0.0 : static_cast<double>(totalHardDepth) / metrics.size()) << '\n';
}
