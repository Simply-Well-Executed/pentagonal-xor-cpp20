// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_NATIVE.hpp"
#include "BLOCKCHANGE_PAGEFILE_MULTIPAGE.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::NATIVE {
struct ITEM {RECORD intent{};F::FRAME frame{};};
struct BATCH_RESULT {RESULT state=RESULT::HOLD;U observed{};};
// Fresh private directory only; immutable input array for entire call.
// Bounded batch, no reopening or retry. No automatic physical allocation.
inline constexpr unsigned BATCH_LIMIT=4096;
BATCH_RESULT create_batch(const wchar_t* directory,const ITEM* items,unsigned count) noexcept;
}
