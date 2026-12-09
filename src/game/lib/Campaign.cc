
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

auto Campaign::create(const Screen screen) const -> IStagePtr
{
  IStagePtr stage{};

  LevelProps props{.player = loadPlayerProps()};

  switch (screen)
  {
    case Screen::WELCOME:
      stage = std::make_unique<WelcomeStage>(m_state, m_screenDims);
      break;
    case Screen::LEVEL:
      stage = std::make_unique<RegularGameStage>(m_state, std::move(props), m_screenDims);
      break;
    case Screen::BOSS_LEVEL:
      stage = std::make_unique<BossGameStage>(m_state, std::move(props), m_screenDims);
      break;
    case Screen::END_GAME:
      stage = std::make_unique<EndStage>(m_state, m_screenDims);
      break;
    case Screen::EXIT:
      return nullptr;
    default:
      throw std::invalid_argument("Unsupported screen " + str(screen));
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

} // namespace invaderz
