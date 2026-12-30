#pragma once

#include "title_catalog.h"

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace vagrant {

// Header facts from the authenticated SLPS_023.77 (Japanese retail); the framework image view holds only mapping facts.
struct ResidentHeaderFacts {
  std::uint32_t entry;
  std::uint32_t globalPointer;
  std::uint32_t textAddress;
  std::uint32_t textBytes;
  std::uint32_t stackBase;
  std::uint32_t stackOffset;
};

inline constexpr ResidentHeaderFacts kResidentHeader{
    .entry = 0x8001F544u,
    .globalPointer = 0u,
    .textAddress = 0x80010000u,
    .textBytes = 0x00052000u,
    .stackBase = 0x801FFFF0u,
    .stackOffset = 0u,
};

// Catalog name of this generation; provisioning names the same strings.
inline constexpr std::string_view kResidentImageName = "SLPS_023.77";

// The measured file size: PS-X header plus text.
inline constexpr std::size_t kResidentFileBytes = 0x800u + kResidentHeader.textBytes;

// Korean fan-patched SLPS_023.77 (same size as Japanese retail) as the host authenticates it. This branch
// targets the Korean-patched disc (CRC32 A59629DE): the SHA-256 is the patched executable, so the pristine
// Japanese retail SLPS_023.77 is not accepted here.
// discCrc32 is only shown as a hint: Korean-patched disc A59629DE, pristine Japanese disc 74C57FC7.
inline constexpr psx::host::TitleIdentity kTitleIdentity{
    .displayName = "Vagrant Story",
    .serial = kResidentImageName,
    .slug = "vagrant",
    .fileSize = kResidentFileBytes,
    .sha256 = "00291a79555cb6a4f6c0c5e944ca39ee3d2f91c96ce76b69def4d24c6ed9b482",
    .entry = kResidentHeader.entry,
    .globalPointer = kResidentHeader.globalPointer,
    .textAddress = kResidentHeader.textAddress,
    .textSize = kResidentHeader.textBytes,
    .stackAddress = kResidentHeader.stackBase,
    .stackOffset = kResidentHeader.stackOffset,
    .discEnvVar = "PSXPORT_VAGRANT_DISC",
    .discExecutablePath = kResidentImageName,
    .discCrc32 = "A59629DE",
    .firstRunPage = &psx::host::productFirstRunPage,
};

} // namespace vagrant
