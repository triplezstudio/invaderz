
#pragma once

#include "CoreObject.hh"
#include "Explosion.hh"
#include "IStage.hh"
#include "Level.hh"
#include "LevelProps.hh"
#include "PlayerUpdater.hh"
#include "Subscreen.hh"

namespace invaderz {

class RegularGameStage : public IStage, public runtime::CoreObject
{
  public:
  RegularGameStage(GameState *state, LevelProps &&props, Eigen::Vector3f screenDims);
  ~RegularGameStage() override = default;

  void loadSounds(IAudioRegistry &registry) override;
  void loadTextures(ITextureRegistry &registry) override;
  void loadFonts(IFontRegistry &registry) override;

  auto update(const FrameData &data) -> StageResult override;
  void processSounds(IAudioEngine &engine) override;
  void render(IRenderer &renderer, const FrameData &data) override;

  private:
  LevelProps m_props{};

  SoundId m_fireSound{};
  SoundId m_explosionSound{};
  TextureId m_background{};
  TextureId m_spaceShip{};
  TextureId m_enemyShip{};
  TextureId m_bullet{};
  TextureId m_enemyBullet{};
  TextureId m_explosion{};
  FontId m_font{};
  FontId m_debugFont{};

  Eigen::Vector3f m_screenDims{};

  Subscreen m_subscreen{Subscreen::LOAD};

  ILevelPtr m_level{};
  PlayerUpdaterPtr m_playerUpdater{};

  int m_shotsToFire{};
  int m_explosionsToStart{};
  std::vector<Explosion> m_explosions{};

  void initialize(Eigen::Vector3f screenDims);

  void processActionKeys(const FrameData &data);

  void renderScoreMenu(IRenderer &renderer, const FrameData &data);
  void renderExplosions(IRenderer &renderer);
};

} // namespace invaderz
