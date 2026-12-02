// SPDX-License-Identifier: 0BSD
#pragma once
#include "REASONABLE.hpp"
namespace GROUNDING {
// Reassess supplied observations without rewriting any evidence flags.
// The caller remains responsible for actual evidence and provenance.
constexpr REASONABLE::STATUS RESTORE(REASONABLE::AXES observed) noexcept {
    return REASONABLE::FOLD_4D(observed);
}
static_assert(RESTORE({})==REASONABLE::STATUS::HOLD);
static_assert(RESTORE({true,true,true,true,true,true})==REASONABLE::STATUS::VALID);
static_assert(RESTORE({true,true,false,true,true,true})==REASONABLE::STATUS::PSYCHOTIC);
}
