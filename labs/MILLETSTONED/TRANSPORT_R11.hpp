#pragma once
// SPDX-License-Identifier: 0BSD
#include "AXIAL_R11.hpp"
namespace milletstoned::lot22 {
inline constexpr unsigned long long CLOCK_HZ=4000000000ULL,CYCLE_AS=250000000ULL;
inline constexpr unsigned LANES=8,PER_DIRECTION=4;
static_assert(CLOCK_HZ*CYCLE_AS==1000000000000000000ULL);
struct Transport {unsigned long long queued[LANES]{},sent[LANES]{},last_as{};};
constexpr bool advance(Transport& out,const unsigned long long (&arrivals)[LANES],unsigned long long now){
 if(now<out.last_as||now-out.last_as<CYCLE_AS)return false;
 Transport z=out;
 for(unsigned i=0;i<LANES;++i){
 if(arrivals[i]>~0ULL-z.queued[i])return false;
 z.queued[i]+=arrivals[i];
 if(z.queued[i]){if(z.sent[i]==~0ULL)return false;--z.queued[i];++z.sent[i];}
 }
 z.last_as=now;out=z;return true;
}
// One bit per lane per modeled cycle; no measured hardware throughput.
// Actual temperature requires calibrated sensor data, power and thermal model.
static_assert(CLOCK_HZ*LANES==32000000000ULL);
}
