// SPDX-License-Identifier: 0BSD
#pragma once
#include "GOLDENFOLD_INIT.hpp"
namespace PUTINITOGETHER {
using namespace GOLDENFOLD;
struct Core { U registers[9]; unsigned id; U epoch; bool ready; };
constexpr Core initialize(Plan p,unsigned id) noexcept {
 if(!p.valid||id>=p.instances)return {};
 Core c{};c.id=id;c.epoch=p.epoch;c.ready=true;return c;
}
constexpr bool load(Core& c,Plan p,unsigned reg,U value) noexcept {
 if(!c.ready||!p.valid||c.id>=p.instances||c.epoch!=p.epoch||reg>=9||value>mask(p.p))return false;
 c.registers[reg]=value;return true;
}
constexpr Witness observe(Core c,unsigned reg) noexcept {
 if(!c.ready||reg>=9)return {};
 return {c.epoch,c.id,c.registers[reg],true};
}
constexpr bool test() noexcept {auto a=initialize(dual,0),b=initialize(dual,1);
 return load(a,dual,0,69)&&load(b,dual,0,69)&&COREAO(dual,observe(a,0),observe(b,0))&&!load(a,dual,0,65536);}
static_assert(test());
}
