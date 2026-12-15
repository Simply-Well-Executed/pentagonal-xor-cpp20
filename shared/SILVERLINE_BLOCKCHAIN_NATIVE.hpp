// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERLINE_BLOCKCHAIN_ENVELOPE.hpp"
namespace GLONASS::SILVERLINE::BLOCKCHAIN::NATIVE {
enum class IO {INVALID,CONFLICT,UNCERTAIN,OBSERVED};
// Private stable local directory. A structurally valid envelope and a
// separately retained expected digest are required. Not release authority.
IO publish(const wchar_t* directory,const ENVELOPE::FRAME& frame,
 const C::H::Digest& expected) noexcept;
IO retrieve(const wchar_t* directory,const C::H::Digest& expected,
 ENVELOPE::FRAME& out) noexcept;
inline constexpr bool DURABILITY_QUALIFIED=false,RELEASE_HOLD=true;
}
