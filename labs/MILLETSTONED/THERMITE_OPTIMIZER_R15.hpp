#pragma once
// SPDX-License-Identifier: 0BSD
#include "THERMITE_PROPERTIES_R15.hpp"
namespace milletstoned::lot26 {
// Compare like-for-like candidates only: same mode, temperatures and useful
// output (work for engine, cold heat for refrigerator). Earliest tie wins.
struct Selection {unsigned index{};T::Result result{};};
template<unsigned N> constexpr bool select(const T::F::Model& m,const T::Request (&r)[N],Selection& out){
 if(!T::domains(m)||!N)return false;
 const auto& base=r[0];
 const U useful=base.mode==T::Mode::engine?base.work_mj:base.cold_mj;
 if(!useful)return false;
 Selection z{};bool found=false;
 for(unsigned i=0;i<N;++i){
 const auto& v=r[i];
 if(v.mode!=base.mode||v.hot_mk!=base.hot_mk||v.cold_mk!=base.cold_mk||
 (v.mode==T::Mode::engine?v.work_mj:v.cold_mj)!=useful)return false;
 T::Result result{};if(!calculate(m,v,result))continue;
 int c=0;if(found&&!compare(result.performance,z.result.performance,c))return false;
 if(!found||c>0){z={i,result};found=true;}
 }
 if(!found)return false;out=z;return true;
}
}
