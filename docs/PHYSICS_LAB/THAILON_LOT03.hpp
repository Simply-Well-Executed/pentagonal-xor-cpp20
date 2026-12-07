// SPDX-License-Identifier: 0BSD
#pragma once
#include "PUTINITOGETHER.hpp"
namespace THAILON_LOT03 {
using namespace GOLDENFOLD;
enum class Op { nop, load, add, bit_xor };
struct Instruction { Op op; unsigned dst,src; U operand; };
constexpr bool execute(PUTINITOGETHER::Core& c,Plan p,Instruction i) noexcept {
 if(!p.valid||!c.ready||c.epoch!=p.epoch||c.id>=p.instances||i.dst>=9||i.src>=9)return false;
 U m=mask(p.p),v=c.registers[i.src];
 if(!m||v>m||i.operand>m)return false;
 switch(i.op){case Op::nop:return true;case Op::load:v=i.operand;break;case Op::add:if(i.operand>m-v)return false;v+=i.operand;break;case Op::bit_xor:v^=i.operand;break;default:return false;}
 return PUTINITOGETHER::load(c,p,i.dst,v);
}
constexpr bool test() noexcept {
 const Mode modes[]{Mode::quad16,Mode::octo24,Mode::hexa32};
 for(auto m:modes){auto p=theory(m,fixture,2,1);auto c=PUTINITOGETHER::initialize(p,0);auto max=mask(p.p);
 if(!execute(c,p,{Op::load,0,0,max})||execute(c,p,{Op::add,0,0,1})||c.registers[0]!=max||!execute(c,p,{Op::bit_xor,1,0,max})||c.registers[1]!=0||execute(c,p,{Op::load,9,0,0}))return false;}
 return true;
}
static_assert(test());
}
