#include "AI.h"

std::unique_ptr<Player> makePlayer(Level l) {
    switch (l) {
        case Level::Easy: return std::make_unique<RandomPlayer>();
        case Level::Medium: return std::make_unique<MinimaxPlayer>();
        case Level::Hard: return std::make_unique<HardPlayer>();
        case Level::Greedy: return std::make_unique<GreedyPlayer>();
        default: return std::make_unique<HardPlayer>();
    }
}
