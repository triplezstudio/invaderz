
#include "Gun.hh"
#include <random>

#include "VectorUtils.hh"
#include <iostream>

namespace invaderz {
namespace {
constexpr auto MIN_FIRING_SPREAD = 0.25f;
constexpr auto MAX_FIRING_SPREAD = 5.0f;
constexpr auto ENEMY_BASE_DAMAGE = 1;

auto generateJitter() -> float
{
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<float> distribution(MIN_FIRING_SPREAD, MAX_FIRING_SPREAD);

  return distribution(gen);
}
} // namespace

auto createLevelBasedGun(const int levelMultiplier, const float bulletSpeed) -> Gun
{
  const auto firingInterval = 1.0f / levelMultiplier;

  return Gun{
    .strategy           = FiringStrategy::JITTERED,
    .baseFiringInterval = firingInterval,
    .nextFiringInterval = firingInterval + generateJitter(),
    .sinceLastFire      = 0.0f,
    .damage             = ENEMY_BASE_DAMAGE * levelMultiplier,
    .bulletSpeed        = bulletSpeed,
    .heading            = Eigen::Vector3f(0.0f, -1.0f, 0.0f),
  };
}

namespace {
// One full turn per 2.5 seconds
constexpr auto ANGULAR_SPEED = 2.0f * std::numbers::pi_v<float> / 2.5f;

auto updateHeading(const Eigen::Vector3f &heading, const float elapsed) -> Eigen::Vector3f
{
  Eigen::Vector2f heading2d(heading(0), heading(1));
  Eigen::Rotation2Df rotation(ANGULAR_SPEED * elapsed);
  heading2d = rotation * heading2d;

  return Eigen::Vector3f(heading2d(0), heading2d(1), heading(2));
}
} // namespace

auto Gun::tryFire(const float elapsed, const Eigen::Vector3f position) -> std::vector<Bullet>
{
  if (strategy == FiringStrategy::ROTATING_SPRAY)
  {
    heading = updateHeading(heading, elapsed);
  }

  sinceLastFire += elapsed;
  if (sinceLastFire < nextFiringInterval)
  {
    return {};
  }

  ++runningBulletCount;
  prepareForNextShot();

  return fire(position);
}

namespace {
constexpr auto BURST_COUNT            = 20;
constexpr auto BURST_PAUSE_MULTIPLIER = 10.0f;
} // namespace

void Gun::prepareForNextShot()
{
  sinceLastFire = 0;

  if (strategy == FiringStrategy::JITTERED)
  {
    auto next          = baseFiringInterval + generateJitter();
    nextFiringInterval = next;
  }
  if (strategy == FiringStrategy::ROTATING_SPRAY)
  {
    if (runningBulletCount == 1)
    {
      nextFiringInterval = baseFiringInterval;
    }
    if (runningBulletCount >= BURST_COUNT)
    {
      runningBulletCount = 0;

      auto next          = BURST_PAUSE_MULTIPLIER * baseFiringInterval;
      nextFiringInterval = next;
    }
  }
}

namespace {
auto fireSingleShot(const Eigen::Vector3f position,
                    const Eigen::Vector3f &heading,
                    const int damage,
                    const float bulletSpeed) -> std::vector<Bullet>
{
  return {
    Bullet{
      .damage          = damage,
      .pos             = position,
      .velocity        = bulletSpeed * heading,
      .canDamagePlayer = true,
    },
  };
}

constexpr auto BAR_BULLET_SPREAD = 380.0f;
constexpr auto BAR_BULLET_COUNT  = 3;

auto fireBarShot(const Eigen::Vector3f position,
                 const Eigen::Vector3f &heading,
                 const int damage,
                 const float bulletSpeed) -> std::vector<Bullet>
{
  const auto xInit    = position(0) - BAR_BULLET_SPREAD / 2.0f;
  const auto y        = position(1);
  const auto interval = BAR_BULLET_SPREAD / BAR_BULLET_COUNT;

  std::vector<Bullet> out{};

  for (auto id = 0; id < BAR_BULLET_COUNT; ++id)
  {
    const auto x = xInit + id * interval;

    Bullet bullet{
      .damage          = damage,
      .pos             = Eigen::Vector3f(x, y, 0.0f),
      .velocity        = bulletSpeed * heading,
      .canDamagePlayer = true,
    };

    out.emplace_back(bullet);
  }

  return out;
}

constexpr auto STAR_BULLET_COUNT = 15;

auto fireStarShot(const Eigen::Vector3f position,
                  const Eigen::Vector3f &heading,
                  const int damage,
                  const float bulletSpeed) -> std::vector<Bullet>
{
  std::vector<Bullet> out{};

  for (auto id = 0; id < STAR_BULLET_COUNT; ++id)
  {
    Eigen::Vector2f start(heading(0), heading(1));

    const auto normalized     = 1.0f * id / (STAR_BULLET_COUNT - 1);
    const auto centeredFactor = normalized - 0.5f;
    const auto scaling        = std::numbers::pi_v<float>;

    Eigen::Rotation2Df rotation(centeredFactor * scaling);

    Eigen::Vector2f direction = rotation * start;

    Bullet bullet{
      .damage          = damage,
      .pos             = position,
      .velocity        = bulletSpeed * Eigen::Vector3f(direction(0), direction(1), 0.0f),
      .canDamagePlayer = true,
    };

    out.emplace_back(bullet);
  }

  return out;
}
} // namespace

auto Gun::fire(const Eigen::Vector3f position) -> std::vector<Bullet>
{
  switch (pattern)
  {
    case FiringPattern::SINGLE:
      return fireSingleShot(position, heading, damage, bulletSpeed);
    case FiringPattern::BAR:
      return fireBarShot(position, heading, damage, bulletSpeed);
    case FiringPattern::STAR:
      return fireStarShot(position, heading, damage, bulletSpeed);
    default:
      throw std::runtime_error("Unexpected firing pattern "
                               + std::to_string(static_cast<int>(pattern)));
  }
}

} // namespace invaderz
