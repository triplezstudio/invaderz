
#pragma once

#include "Campaign.hh"
#include "CoreObject.hh"
#include "IStage.hh"

namespace invaderz {

class Game : public runtime::CoreObject
{
  public:
  Game(Campaign &&campaign);
  ~Game() override = default;

  bool update(const FrameData &data);
  void processSounds(IAudioEngine &engine);
  void render(IRenderer &renderer, const FrameData &data);

  private:
  Campaign m_campaign;
  IStagePtr m_stage{};
};

} // namespace invaderz
