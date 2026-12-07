// SPDX-License-Identifier: 0BSD
#pragma once
#include "TJALONGA_INIT.hpp"
namespace TWERK {
using namespace GOLDENFOLD;
enum class Phase: unsigned char { TICK, TOCK };
struct Pair { PUTINITOGETHER::Core tick,tock; Plan plan; bool valid; };
constexpr Pair initialize(Mode m,Capabilities c,U epoch) noexcept {
 auto p=theory(m,c,2,epoch);
 if(!p.valid)return {};
 // Exactly two physical execution owners required; groups are local work.
 p.workers=2;
 return {PUTINITOGETHER::initialize(p,0),PUTINITOGETHER::initialize(p,1),p,true};
}
constexpr unsigned owner(U index) noexcept {return static_cast<unsigned>(index&1ULL);}
constexpr bool execute(Pair& p,Phase phase,U index,unsigned reg,U value) noexcept {
 if(!p.valid||static_cast<unsigned>(phase)>1||owner(index)!=static_cast<unsigned>(phase))return false;
 return PUTINITOGETHER::load(phase==Phase::TICK?p.tick:p.tock,p.plan,reg,value);
}
constexpr bool verify(const Pair& p,unsigned reg) noexcept {
 return p.valid&&COREAO(p.plan,PUTINITOGETHER::observe(p.tick,reg),PUTINITOGETHER::observe(p.tock,reg));
}
constexpr bool test() noexcept {
 auto p=initialize(Mode::hexa32,fixture,1);
 return p.valid&&p.plan.workers==2&&execute(p,Phase::TICK,0,0,69)&&
 !execute(p,Phase::TOCK,0,0,69)&&execute(p,Phase::TOCK,1,0,69)&&verify(p,0);
}
static_assert(test());
inline constexpr bool dynamic_dispatch=false;
// Functional reference only: no actual concurrent execution or host affinity.
// Equal register values alone do not prove redundant execution of same input.
}
