
#pragma once

#include "LevelType.hh"
#include <optional>

namespace invaderz {

struct StageResult
{
  bool finished{false};
  std::optional<LevelType> next{};
};

} // namespace invaderz