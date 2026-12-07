// SPDX-License-Identifier: 0BSD
#pragma once
#include "SEGONYNDOGBOXXY.hpp"
namespace THAILON_LOT00 {
using namespace GOLDENFOLD;
constexpr bool profile_valid(Profile p) noexcept {
 return p.valid&&((p.groups==4&&p.bits==16)||(p.groups==8&&p.bits==24)||(p.groups==6&&p.bits==32));
}
constexpr bool plan_valid(Plan p,Capabilities c) noexcept {
 return profile_valid(p.p)&&p.valid&&p.epoch&&p.instances>=1&&p.instances<=2&&
 c.coherent&&c.clock_verified&&c.physical_cores>=p.instances&&c.logical_threads>=c.physical_cores&&
 p.workers>=p.instances&&p.workers<=c.physical_cores&&p.workers<=p.p.groups*p.instances;
}
constexpr bool fixture_matrix() noexcept {
 const Mode modes[]{Mode::quad16,Mode::octo24,Mode::hexa32};
 for(auto m:modes)for(unsigned n=1;n<=2;++n){
 auto p=theory(m,fixture,n,1);
 if(!plan_valid(p,fixture)||theory(m,fixture,n,0).valid)return false;
 if(theory(m,{ISA::portable,0,0,true,true},n,1).valid)return false;
 if(theory(m,{ISA::portable,2,2,false,true},n,1).valid)return false;
 if(theory(m,{ISA::portable,2,2,true,false},n,1).valid)return false;
 }
 return !profile_valid({4,32,true})&&!profile_valid({8,16,true})&&
 !theory(static_cast<Mode>(255),fixture,2,1).valid&&SEGONYNDOGBOXXY::practum();
}
static_assert(fixture_matrix());
inline constexpr bool native_execution_verified=false;
inline constexpr bool pair_complete=false;
}
