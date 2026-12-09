
#pragma once

#include "IAudioRegistry.hh"
#include "IFontRegistry.hh"
#include "IStage.hh"
#include "ITextureRegistry.hh"
#include "LevelProps.hh"
#include "LevelType.hh"
#include <eigen3/Eigen/Eigen>
#include <nlohmann/json.hpp>
#include <vector>

namespace invaderz {

class Campaign
{
  public:
  Campaign(IAudioRegistry &audioRegistry,
           IFontRegistry &fontRegistry,
           ITextureRegistry &textureRegistry,
           GameState *state,
           Eigen::Vector3f screenDims,
           const std::string &campaignFile);
  ~Campaign() = default;

  auto create(const LevelType type) const -> IStagePtr;

  private:
  nlohmann::json m_campaign{};

  IAudioRegistry &m_audioRegistry;
  IFontRegistry &m_fontRegistry;
  ITextureRegistry &m_textureRegistry;

  GameState *m_state{};

  Eigen::Vector3f m_screenDims{};

  void loadFromFile(const std::string &file);
  auto loadPlayerProps() const -> PlayerProps;
  auto loadLevels() const -> std::vector<LevelProps>;
};

} // namespace invaderz
