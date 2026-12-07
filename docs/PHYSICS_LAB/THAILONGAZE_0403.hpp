// SPDX-License-Identifier: 0BSD
#pragma once
#include "THAILON_LOT03.hpp"
#include "THAILON_LOT04.hpp"
namespace THAILONGAZE_0403 {
using namespace GOLDENFOLD;
inline constexpr unsigned YIN=4,YAN=3;
enum class AIRGAP { GOLD };
struct YING { U transaction,epoch,value; unsigned address,bank; bool ready; };
struct YANYAN { U transaction,epoch,value; unsigned address,bank; bool ready; };
struct CORE { YING ying; YANYAN yanyan; AIRGAP gap; bool agreed; };
constexpr CORE THAILONGAZE(YING a,YANYAN b) noexcept {
 return {a,b,AIRGAP::GOLD,a.ready&&b.ready&&a.transaction&&a.epoch&&a.transaction==b.transaction&&a.epoch==b.epoch&&a.address<32&&a.bank<2&&a.address==b.address&&a.bank==b.bank&&a.value==b.value};
}
static_assert(THAILONGAZE({1,1,69,0,0,true},{1,1,69,0,0,true}).agreed);
static_assert(!THAILONGAZE({1,1,69,0,0,true},{2,1,69,0,0,true}).agreed);
// GOLD is a logical custody boundary, not electrical insulation.
// Agreement compares supplied witnesses; provenance/authentication not proven.
}
