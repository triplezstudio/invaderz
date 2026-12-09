
#pragma once

#include <string>

namespace invaderz {

enum class LevelType
{
  WELCOME,
  LEVEL,
  BOSS_LEVEL,
  END_GAME,
  EXIT
};

auto str(const LevelType type) -> std::string;

} // namespace invaderz
