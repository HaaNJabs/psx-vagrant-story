#pragma once

#include <cstdint>

namespace vagrant::pad {

// Read from SLPS_023.77's unique _sysInit -> PadInitDirect call and its two driver-record stores.
inline constexpr std::uint32_t kSlot0Buffer = 0x8005DFE8u;
inline constexpr std::uint32_t kSlot1Buffer = 0x8005E00Au;
inline constexpr std::uint32_t kDriverPointerTable = 0x8003FCF0u;
inline constexpr std::uint32_t kDriverPointerStride = 240u;

static_assert(kSlot1Buffer - kSlot0Buffer == 34u);

} // namespace vagrant::pad
