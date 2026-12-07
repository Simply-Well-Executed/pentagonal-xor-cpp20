// SPDX-License-Identifier: 0BSD
#pragma once
#include "AMERICANFOOTIE.hpp"
namespace THAILON_LOT04 {
using namespace GOLDENFOLD;
struct Journal { AMERICANFOOTIE::Memory retained; unsigned bank,addr; U pending; bool staged; };
constexpr bool stage(Journal& j,unsigned b,unsigned a,U v) noexcept {
 if(j.staged||!j.retained.plan.valid||b>=j.retained.plan.instances||b>=2||a>=32||v>mask(j.retained.plan.p))return false;
 j.bank=b;j.addr=a;j.pending=v;j.staged=true;return true;
}
constexpr bool commit(Journal& j) noexcept {
 if(!j.staged||!AMERICANFOOTIE::store(j.retained,j.bank,j.addr,j.pending))return false;
 j.staged=false;return true;
}
constexpr void interrupt(Journal& j) noexcept {j.staged=false;j.pending=0;j.bank=0;j.addr=0;}
constexpr bool test() noexcept {
 Journal j{AMERICANFOOTIE::initialize(dual),0,0,0,false};
 if(!stage(j,0,0,69))return false;interrupt(j);
 if(AMERICANFOOTIE::read(j.retained,0,0).ready)return false;
 if(!stage(j,0,0,0)||!commit(j)||!stage(j,0,0,69))return false;interrupt(j);
 auto w=AMERICANFOOTIE::read(j.retained,0,0);
 return w.ready&&w.value==0&&!AMERICANFOOTIE::read(j.retained,1,0).ready;
}
static_assert(test());
// Simulated atomic commit boundary; not actual power-loss durability.
}
