
#include "Game.hh"

namespace invaderz {

Game::Game(Campaign &&campaign)
  : runtime::CoreObject("game")
  , m_campaign(campaign)
{
  m_stage = m_campaign.create(LevelType::WELCOME);
}

bool Game::update(const FrameData &data)
{
  auto result = m_stage->update(data);
  if (result.next.has_value())
  {
    m_stage = m_campaign.create(*result.next);
  }

  return !result.next.has_value() || *result.next != LevelType::EXIT;
}

void Game::processSounds(IAudioEngine &engine)
{
  if (m_stage != nullptr)
  {
    m_stage->processSounds(engine);
  }
}

void Game::render(IRenderer &renderer, const FrameData &data)
{
  if (m_stage != nullptr)
  {
    m_stage->render(renderer, data);
  }
}

} // namespace invaderz
