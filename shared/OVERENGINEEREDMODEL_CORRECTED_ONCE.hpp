// SPDX-License-Identifier: 0BSD
#pragma once
#include "DERECOREAUM.hpp"
namespace OVERENGINEEREDMODEL_CORRECTED_ONCE {
using namespace themostjigwithalonga;
struct RESULT { DERECOREAUM::WITNESS witness; bool qualified; };
constexpr RESULT EXECUTE(JIG e) noexcept {
 const auto w=DERECOREAUM::EXECUTE(e);
 return {w,w.valid};
}
inline constexpr JIG COREAO{3,4,5,300,true};
inline constexpr auto WITNESS=EXECUTE(COREAO);
static_assert(WITNESS.qualified);
static_assert(WITNESS.witness.NICE&&WITNESS.witness.KIND&&WITNESS.witness.REVERSIBLE);
static_assert(WITNESS.witness.source.EXPONENT==300);
static_assert(WITNESS.witness.YIN.EXPONENT==299);
static_assert(WITNESS.witness.YANG.EXPONENT==301);
static_assert(DERECOREAUM::SAME(STEPUP(WITNESS.witness.YIN),COREAO));
static_assert(DERECOREAUM::SAME(STEPDOWN(WITNESS.witness.YANG),COREAO));
static_assert(EXECUTE({3,4,5,23,true}).qualified);
static_assert(EXECUTE({3,4,5,-300,true}).qualified);
static_assert(!EXECUTE({3,4,5,MAX_EXP,true}).qualified);
static_assert(!EXECUTE({3,4,5,MIN_EXP,true}).qualified);
static_assert(!EXECUTE({3,4,6,300,true}).qualified);
}
