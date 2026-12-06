// SPDX-License-Identifier: 0BSD
#pragma once
namespace SOS {
// Local assistance signal only. No emergency dispatch or network operation.
enum class STATE : unsigned char { IDLE, HELP_REQUESTED };
inline constexpr STATE HELP_ME_HELP_YOU=STATE::HELP_REQUESTED;
}
