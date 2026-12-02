
#pragma once

#include "Bullet.hh"

namespace invaderz {

enum class FiringStrategy
{
  CONSTANT,
  JITTERED,
  ROTATING_SPRAY,
};

enum class FiringPattern
{
  SINGLE,
  BAR,
  STAR,
};

struct Gun
{
  FiringPattern pattern{FiringPattern::SINGLE};
  FiringStrategy strategy{FiringStrategy::CONSTANT};
  float baseFiringInterval{};
  float nextFiringInterval{};
  float sinceLastFire{0.0f};
  int runningBulletCount{0};
  int damage{};
  float bulletSpeed{};

  Eigen::Vector3f heading{};

  auto tryFire(const float elapsed, const Eigen::Vector3f position) -> std::vector<Bullet>;

  private:
  void prepareForNextShot();
  auto fire(const Eigen::Vector3f position) -> std::vector<Bullet>;
};

auto createLevelBasedGun(const int levelMultiplier, const float bulletSpeed) -> Gun;

} // namespace invaderz
