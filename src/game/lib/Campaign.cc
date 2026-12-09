
#include "Campaign.hh"
#include "BossGameStage.hh"
#include "EndStage.hh"
#include "RegularGameStage.hh"
#include "WelcomeStage.hh"
#include <format>
#include <fstream>
#include <nlohmann/json.hpp>

namespace invaderz {

Campaign::Campaign(IAudioRegistry &audioRegistry,
                   IFontRegistry &fontRegistry,
                   ITextureRegistry &textureRegistry,
                   GameState *state,
                   Eigen::Vector3f screenDims,
                   const std::string &campaignFile)

  : m_audioRegistry(audioRegistry)
  , m_fontRegistry(fontRegistry)
  , m_textureRegistry(textureRegistry)
  , m_state(state)
  , m_screenDims(std::move(screenDims))
{
  loadFromFile(campaignFile);
}

auto Campaign::create(const LevelType type) const -> IStagePtr
{
  IStagePtr stage{};

  const auto levels = loadLevels();
  for (auto props : levels)
  {
    if (props.type == type)
    {
      switch (type)
      {
        case LevelType::WELCOME:
          stage = std::make_unique<WelcomeStage>(m_state, m_screenDims);
          break;
        case LevelType::LEVEL:
          stage = std::make_unique<RegularGameStage>(m_state, std::move(props), m_screenDims);
          break;
        case LevelType::BOSS_LEVEL:
          stage = std::make_unique<BossGameStage>(m_state, std::move(props), m_screenDims);
          break;
        case LevelType::END_GAME:
          stage = std::make_unique<EndStage>(m_state, m_screenDims);
          break;
        case LevelType::EXIT:
          return nullptr;
        default:
          throw std::invalid_argument("Unsupported type " + str(type));
      }
    }
  }

  stage->loadSounds(m_audioRegistry);
  stage->loadTextures(m_textureRegistry);
  stage->loadFonts(m_fontRegistry);

  return stage;
}

void Campaign::loadFromFile(const std::string &file)
{
  const auto path = std::format("{}/campaigns/{}", std::getenv("ASSET_FOLDER"), file);

  std::ifstream campaignFile(path);
  m_campaign = nlohmann::json::parse(campaignFile);

  auto &player   = m_campaign["player"];
  m_state->lives = player["initial_lives"];
}

auto Campaign::loadPlayerProps() const -> PlayerProps
{
  const auto &player = m_campaign["player"];

  Eigen::Vector3f dims(player["dimensions"]["x"],
                       player["dimensions"]["y"],
                       player["dimensions"]["z"]);

  return PlayerProps{
    .dimensions  = dims,
    .shipTexture = player["ship_texture"],
  };
}

NLOHMANN_JSON_SERIALIZE_ENUM(LevelType,
                             {
                               {LevelType::WELCOME, "WELCOME"},
                               {LevelType::LEVEL, "LEVEL"},
                               {LevelType::BOSS_LEVEL, "BOSS_LEVEL"},
                               {LevelType::END_GAME, "END_GAME"},
                               {LevelType::EXIT, "EXIT"},
                             });

auto Campaign::loadLevels() const -> std::vector<LevelProps>
{
  std::vector<LevelProps> out{};

  const auto playerProps = loadPlayerProps();

  for (const auto &levelData : m_campaign["levels"])
  {
    LevelProps props{
      .type   = levelData["type"],
      .player = playerProps,
    };

    out.push_back(props);
  }

  return out;
}

} // namespace invaderz
