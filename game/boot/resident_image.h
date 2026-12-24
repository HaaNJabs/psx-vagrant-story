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

// SLPS_023.77 (Japanese retail) as the host authenticates it; the SHA-256 is the Japanese retail executable.
// A Korean fan patch that leaves SLPS_023.77 untouched is accepted; a patch that edits this file needs its
// digest added here (psxport admits a single digest per title).
// discCrc32 is only shown as a hint: pristine Japanese disc 74C57FC7, Korean-patched disc A59629DE.
inline constexpr psx::host::TitleIdentity kTitleIdentity{
    .displayName = "Vagrant Story",
    .serial = kResidentImageName,
    .slug = "vagrant",
    .fileSize = kResidentFileBytes,
    .sha256 = "5e2c9ad135d4f32418a02f785b9fa3687ab738b1f2d91dc7ef7a74648345250d",
    .entry = kResidentHeader.entry,
    .globalPointer = kResidentHeader.globalPointer,
    .textAddress = kResidentHeader.textAddress,
    .textSize = kResidentHeader.textBytes,
    .stackAddress = kResidentHeader.stackBase,
    .stackOffset = kResidentHeader.stackOffset,
    .discEnvVar = "PSXPORT_VAGRANT_DISC",
    .discExecutablePath = kResidentImageName,
    .discCrc32 = "74C57FC7",
};

} // namespace vagrant
