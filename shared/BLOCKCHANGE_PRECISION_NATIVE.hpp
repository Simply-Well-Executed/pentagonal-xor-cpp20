// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PRECISION_WIRE.hpp"
namespace GLONASS::BLOCKCHANGE::PRECISION::NATIVE {
enum class IO {INVALID,CONFLICT,UNCERTAIN,OBSERVED};
// Trusted private local directory, distinct from pagefile and observation archives.
IO publish(const wchar_t* directory,const RECEIPT& receipt) noexcept;
IO retrieve(const wchar_t* directory,const CONTEXT& context,const SLOT& slot,RECEIPT& out) noexcept;
// Read-only hash of exact file bytes. Caller owns stable path custody.
IO hash_file(const wchar_t* path,H::Digest& out) noexcept;
inline constexpr bool DURABILITY_QUALIFIED=false;
}
