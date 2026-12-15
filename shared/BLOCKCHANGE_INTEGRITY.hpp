// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_UNPAGING.hpp"
namespace GLONASS::BLOCKCHANGE {
// Qualification is separate from content reconstruction. Until the
// native backend, independent receipts and complete accounting exist,
// no paging evidence can be promoted to release readiness.
constexpr STATUS qualification(const CGMPX::GOAL* g,const CGMPX::B::SOURCE* s,
 const CGMPX::Z::WITNESS* w,const CGMPX::INTEGRITY* i) noexcept {
 const auto state=CGMPX::assess(g,s,w,i);
 return state==STATUS::CONTRADICTED?state:STATUS::HOLD;
}
inline constexpr bool RELEASE_HOLD=true;
}
