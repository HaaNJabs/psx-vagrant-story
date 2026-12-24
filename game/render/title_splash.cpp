#include "render/title_splash.h"

#include "boot/guest_rect.h"
#include "boot/resident_facts.h"
#include "core.h"
#include "render/title_splash_facts.h"
#include "runtime/state_codec.h"

#include <cstdlib>
#include <lucent/log.h>

namespace vagrant {

namespace {

// Japanese TITLE `_displayPublisherAndDeveloper` (0x8006FDCC): one Squaresoft logo image, then a single
// 192-field sprite loop (fade in over fields 0..31, out over 160..191). The USA build additionally drew a
// publisher logo and ran two 364-field loops; the Japanese build has neither.

// Fields the Japanese splash runs (0xC0): i = 0..191.
constexpr std::uint32_t kSplashFields = 0xC0u;
// First field whose fade-out starts (0xA0); fade is (i - 0x9F) * 4.
constexpr std::uint32_t kFadeOutStart = 0xA0u;
// Sprite call arguments at 0x8006FED4..0x8006FED8.
constexpr std::uint32_t kDeveloperSpriteXy = 0x00700060u;
constexpr std::uint32_t kDeveloperSpriteClut = 0x3F40F000u;
constexpr std::uint32_t kDeveloperSpriteWh = 0x000D0080u;

} // namespace

TitleSplashPhase::TitleSplashPhase() : TitleSplashPhase(productionResidentCallServices()) {
}

TitleSplashPhase::TitleSplashPhase(ResidentCallServices services) : services_(services) {
  if (!services_.call0 || !services_.call1 || !services_.call2 || !services_.call4) {
    lucent::error("vagrant-title", "TitleSplashPhase requires every finite guest-call service");
    std::abort();
  }
}

void TitleSplashPhase::begin(Core &core) {
  if (state_ != TitleSplashState::Cold) {
    lucent::error("vagrant-title", "TITLE splash began more than once");
    std::abort();
  }

  monoSound_ = core.mem_r8(title_splash::kSettings + 10u);
  vibrationOn_ = core.mem_r8(title_splash::kSettings + 11u);
  services_.call4(core, title_splash::kMemset, title_splash::kSettings, 0u, 0x20u, 0u);
  core.mem_w16(title_splash::kSettings + 2u, 0x02D8u);
  core.mem_w8(title_splash::kSettings + 8u, 1u);
  core.mem_w8(title_splash::kSettings + 9u, 3u);
  core.mem_w32(title_splash::kSettings, core.mem_r32(title_splash::kSettings) | 0x30u);
  core.mem_w8(title_splash::kSettings + 1u, 1u);

  // _displayPublisherAndDeveloper keeps this exact 0xB0-byte frame live across its field loop.
  core.r[29] -= 0xB0u;
  const std::uint32_t rect = core.r[29] + 0x90u;
  guest::writeRect(core, rect, 0, 0, 320, 512);
  services_.call4(core, title_splash::kClearImage, rect, 0u, 0u, 0u);
  // The Japanese splash loads one developer image: DrawImage(0x00F00000, 0x8007308C, 0x000E0020, 0).
  services_.call4(core, title_splash::kDrawImage, 0x00F00000u, title_splash::kDeveloperData, 0x000E0020u, 0u);

  const std::uint32_t disp = core.r[29] + 0x18u;
  const std::uint32_t draw = core.r[29] + 0x30u;
  core.mem_w32(core.r[29] + 0x10u, 240u);
  services_.call4(core, title_splash::kSetDefDispEnv, disp, 0u, 256u, 320u);
  core.mem_w32(core.r[29] + 0x10u, 240u);
  services_.call4(core, title_splash::kSetDefDrawEnv, draw, 0u, 0u, 320u);
  core.mem_w16(disp + 10u, 8u);
  core.mem_w16(disp + 14u, 224u);
  services_.call1(core, title_splash::kPutDispEnv, disp);
  services_.call1(core, title_splash::kPutDrawEnv, draw);
  services_.call1(core, title_splash::kDrawSync, 0u);
  state_ = TitleSplashState::InitialFieldWait;
}

void TitleSplashPhase::setDisplayEnvironments(Core &core, std::uint32_t index) {
  const std::uint32_t disp = core.r[29] + 0x18u;
  const std::uint32_t draw = core.r[29] + 0x30u;
  core.mem_w32(core.r[29] + 0x10u, 240u);
  services_.call4(core, title_splash::kSetDefDispEnv, disp, 0u, (index & 1u) * 256u, 320u);
  core.mem_w32(core.r[29] + 0x10u, 240u);
  services_.call4(core, title_splash::kSetDefDrawEnv, draw, 0u, (1u - (index & 1u)) * 256u, 320u);
  core.mem_w16(disp + 10u, 8u);
  core.mem_w16(disp + 14u, 224u);
}

void TitleSplashPhase::beginDeveloperField(Core &core) {
  std::uint32_t fade = 0u;
  if (fieldIndex_ < 32u) {
    fade = (31u - fieldIndex_) * 4u;
  } else if (fieldIndex_ >= kFadeOutStart) {
    fade = (fieldIndex_ - (kFadeOutStart - 1u)) * 4u;
  }
  services_.call4(core,
                  title_splash::kDrawSprite,
                  kDeveloperSpriteXy,
                  kDeveloperSpriteClut,
                  kDeveloperSpriteWh,
                  fade << 16u);
  setDisplayEnvironments(core, fieldIndex_);
  state_ = TitleSplashState::DeveloperFieldWait;
}

void TitleSplashPhase::finishEnvironment(Core &core) {
  services_.call1(core, title_splash::kSetDispMask, 0u);
  core.r[29] += 0xB0u;
  core.mem_w8(title_splash::kSettings + 10u, monoSound_ != 0u ? 1u : 0u);
  core.mem_w8(title_splash::kSettings + 11u, vibrationOn_ != 0u ? 1u : 0u);
  services_.call1(core, title_splash::kSetMonoSound, core.mem_r8(title_splash::kSettings + 10u));
  services_.call1(core, title_splash::kSetCdVolume, 0x7Fu);
  services_.call4(core, title_splash::kMemset, title_splash::kInventoryIndices, 0u, 0xB0u, 0u);
  core.mem_w8(title_splash::kStateFlags + 1u, 1u);
  core.mem_w8(title_splash::kStateFlags + 0x11Cu, 1u);
  state_ = TitleSplashState::Complete;
}

void TitleSplashPhase::advanceAfterField(Core &core) {
  if (state_ == TitleSplashState::Cold || state_ == TitleSplashState::Complete) {
    return;
  }
  if (state_ == TitleSplashState::InitialFieldWait) {
    services_.call1(core, title_splash::kSetDispMask, 1u);
    fieldIndex_ = 0u;
    beginDeveloperField(core);
    return;
  }

  const std::uint32_t disp = core.r[29] + 0x18u;
  const std::uint32_t draw = core.r[29] + 0x30u;
  // The Japanese loop does not poll the pad; it runs all 192 fields.
  services_.call1(core, title_splash::kPutDispEnv, disp);
  services_.call1(core, title_splash::kPutDrawEnv, draw);
  if (++fieldIndex_ < kSplashFields) {
    beginDeveloperField(core);
    return;
  }
  finishEnvironment(core);
}

void TitleSplashPhase::save(psx::platform::BlobWriter &out) const {
  state::writeEnum(out, state_);
  out.u32(fieldIndex_);
  out.u8(monoSound_);
  out.u8(vibrationOn_);
}

bool TitleSplashPhase::load(psx::platform::BlobReader &in, std::string &error) {
  if (!state::readEnum(in, state_, TitleSplashState::Complete)) {
    error = "the title splash phase is not one this build knows";
    return false;
  }
  fieldIndex_ = in.u32();
  monoSound_ = in.u8();
  vibrationOn_ = in.u8();
  return in.decoded("title splash", error);
}

} // namespace vagrant
