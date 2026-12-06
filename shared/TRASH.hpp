// SPDX-License-Identifier: 0BSD
#pragma once
#include "NEVERNEVERNEVER.hpp"
namespace TRASH {
inline constexpr bool FORWARD=false,EXECUTE=false,PRESERVE_PROVENANCE=true,CLEANUP_REQUIRED=true;
struct RECEIPT {NEVERNEVERNEVER::EVENT evidence;bool terminated;};
constexpr RECEIPT DISCARD(NEVERNEVERNEVER::EVENT e) noexcept {
    return {e,true};
}
}
