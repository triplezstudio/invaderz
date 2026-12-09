
#include "LevelType.hh"

namespace invaderz {

auto str(const LevelType type) -> std::string
{
  switch (type)
  {
    case LevelType::WELCOME:
      return "welcome";
    case LevelType::LEVEL:
      return "level";
    case LevelType::BOSS_LEVEL:
      return "boss_level";
    case LevelType::END_GAME:
      return "end_game";
    case LevelType::EXIT:
      return "exit";
    default:
      return "unknown";
  };
}

} // namespace invaderz
