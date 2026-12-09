
#pragma once

#include <eigen3/Eigen/Eigen>

namespace invaderz {

struct PlayerProps
{
  std::string shipTexture{};
};

struct LevelProps
{
  PlayerProps player{};
};

} // namespace invaderz
