#pragma once
#include "core/GameState.h"
#include <string>

namespace SaveLoad {
bool saveGame(const GameState& s, const std::string& path);
bool loadGame(const std::string& path, GameState& out);
}
