// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_BATCH_SCAN.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::NATIVE {
// Caller owns trusted stable private directory; fresh scan output required.
// Read-only observation, never restart permission.
SCAN inspect_batch(const wchar_t* directory,BATCH_SCAN& out) noexcept;
}
