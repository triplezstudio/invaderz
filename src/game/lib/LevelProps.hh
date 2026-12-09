
#pragma once

#include "LevelType.hh"
#include <eigen3/Eigen/Eigen>

namespace invaderz {

struct PlayerProps
{
  Eigen::Vector3f dimensions{};
  std::string shipTexture{};
};

struct LevelProps
{
  LevelType type{};
  PlayerProps player{};
};

} // namespace invaderz
