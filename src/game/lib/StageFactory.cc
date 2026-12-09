
#include "StageFactory.hh"
#include "BossGameStage.hh"
#include "EndStage.hh"
#include "RegularGameStage.hh"
#include "WelcomeStage.hh"
#include <format>
#include <fstream>
#include <nlohmann/json.hpp>

#include <iostream>

namespace invaderz {

StageFactory::StageFactory(IAudioRegistry &audioRegistry,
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
  loadCampaignFromFile(campaignFile);
}

auto StageFactory::create(const Screen screen) const -> IStagePtr
{
  IStagePtr stage{};

  switch (screen)
  {
    case Screen::WELCOME:
      stage = std::make_unique<WelcomeStage>(m_state, m_screenDims);
      break;
    case Screen::LEVEL:
      stage = std::make_unique<RegularGameStage>(m_state, m_screenDims);
      break;
    case Screen::BOSS_LEVEL:
      stage = std::make_unique<BossGameStage>(m_state, m_screenDims);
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

void StageFactory::loadCampaignFromFile(const std::string &file)
{
  const auto path = std::format("{}/campaigns/{}", std::getenv("ASSET_FOLDER"), file);

  std::ifstream campaignFile(path);
  nlohmann::json data = nlohmann::json::parse(campaignFile);

  auto &player   = data["player"];
  m_state->lives = player["initial_lives"];
}

} // namespace invaderz
