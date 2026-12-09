
#pragma once

#include <eigen3/Eigen/Eigen>

namespace invaderz {

struct PlayerProps
{
  Eigen::Vector3f dimensions{};
  std::string shipTexture{};
};

struct LevelProps
{
  PlayerProps player{};
};

} // namespace invaderz
