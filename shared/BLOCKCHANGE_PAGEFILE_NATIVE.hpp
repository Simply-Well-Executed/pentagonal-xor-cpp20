// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_QUARANTINE.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::NATIVE {
// Explicit fresh-store operation only. Existing files are never replaced.
// Caller supplies a trusted private local directory, without reparse points.
// No automatic recovery admission or eviction.
enum class RESULT {HOLD,INVALID,CONFLICT,IO_UNCERTAIN,OBSERVED};
RESULT create_first(const wchar_t* directory,const RECORD& intent,
 const F::FRAME& frame) noexcept;
inline constexpr bool REOPEN_WRITE_AUTHORIZED=false;
}
