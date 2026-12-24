#pragma once

#include <cstdint>

namespace vagrant::title_splash {

// TITLE.PRG facts around _displayPublisherAndDeveloper's VSync boundaries.
inline constexpr std::uint32_t kInitGameData = 0x80072278u;
inline constexpr std::uint32_t kGameSaveScreen = 0x8006F63Cu;
inline constexpr std::uint32_t kMemset = 0x80026EB4u;
inline constexpr std::uint32_t kDrawImage = 0x800693DCu;
inline constexpr std::uint32_t kDrawSprite = 0x8006AFB8u;
inline constexpr std::uint32_t kClearImage = 0x800287D4u;
inline constexpr std::uint32_t kSetDefDispEnv = 0x8002B434u;
inline constexpr std::uint32_t kSetDefDrawEnv = 0x8002B374u;
inline constexpr std::uint32_t kPutDispEnv = 0x80028E80u;
inline constexpr std::uint32_t kPutDrawEnv = 0x80028CB4u;
inline constexpr std::uint32_t kDrawSync = 0x80028650u;
inline constexpr std::uint32_t kSetDispMask = 0x800285B8u;
inline constexpr std::uint32_t kProcessPadState = 0x80043940u;
inline constexpr std::uint32_t kSetMonoSound = 0x800468BCu;
inline constexpr std::uint32_t kSetCdVolume = 0x80013230u;

inline constexpr std::uint32_t kSettings = 0x80060018u;
inline constexpr std::uint32_t kTitleScreenCount = 0x8004A528u;
inline constexpr std::uint32_t kInventoryIndices = 0x800619D0u;
inline constexpr std::uint32_t kStateFlags = 0x80061590u;
inline constexpr std::uint32_t kIntroMoviePlaying = 0x800DD6DCu;
inline constexpr std::uint32_t kButtonsState = 0x8005E230u;
// The Japanese build draws no publisher logo; the USA kPublisherData blob has no Japanese counterpart.
inline constexpr std::uint32_t kDeveloperData = 0x8007308Cu;

} // namespace vagrant::title_splash
