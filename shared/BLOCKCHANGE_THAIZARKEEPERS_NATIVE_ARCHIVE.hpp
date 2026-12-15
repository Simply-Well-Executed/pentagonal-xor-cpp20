// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_THAIZARKEEPERS_RECEIPT.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::PERSISTENCE::ARCHIVE {
enum class PUBLICATION {INVALID,CONFLICT,IO_UNCERTAIN,OBSERVED};
// Dedicated trusted local receipt directory, separate from pagefile inventory.
// Caller guarantees stable private namespace. No replacement or retry.
PUBLICATION publish_new(const wchar_t* directory,const OBSERVATION& observation) noexcept;
PUBLICATION read_existing(const wchar_t* directory,const REQUEST& expected,
 OBSERVATION& out) noexcept;
inline constexpr bool DURABILITY_QUALIFIED=false;
}
