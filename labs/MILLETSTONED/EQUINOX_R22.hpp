#pragma once
// SPDX-License-Identifier: 0BSD
#include "PENTAGONAL_XOR_R21.hpp"
namespace milletstoned::lot33 {
using U=lot28::U;using Ratio=lot28::Ratio;
struct Resistance {Ratio ohms{};};
struct Conductance {Ratio siemens{};};
inline constexpr U MICROOHMS_PER_OHM=1000000;
constexpr bool bond(unsigned n,Resistance& out){
 Ratio z{};if(!n||!lot26::reduce({n,MICROOHMS_PER_OHM},z))return false;out={z};return true;
}
enum class Connection {series,parallel};
struct Result {Resistance resistance{};Conductance conductance{};};
constexpr bool calci(const unsigned (&b)[5],Connection mode,Result& out){
 if(lot32::bonds(b)!=lot32::BondStatus::valid||(mode!=Connection::series&&mode!=Connection::parallel))return false;
 Ratio sum{0,1};
 for(auto n:b){
 Resistance r{};Ratio x{},z{};if(!bond(n,r))return false;
 if(mode==Connection::series)x=r.ohms;else if(!lot28::divide({1,1},r.ohms,x))return false;
 if(!lot28::add(sum,x,z))return false;sum=z;
 }
 Result z{};
 if(mode==Connection::series){z.resistance={sum};if(!lot28::divide({1,1},sum,z.conductance.siemens))return false;}
 else {z.conductance={sum};if(!lot28::divide({1,1},sum,z.resistance.ohms))return false;}
 out=z;return true;
}
// Independent closed-form witness for the fixed 1:4:7:6:2 network.
// Parallel reciprocal sum = 173/84 per microohm.
constexpr bool calcu(const unsigned (&b)[5],Connection mode,const Result& r){
 if(lot32::bonds(b)!=lot32::BondStatus::valid)return false;
 if(mode==Connection::series)return lot26::equal(r.resistance.ohms,{1,50000})&&lot26::equal(r.conductance.siemens,{50000,1});
 if(mode==Connection::parallel)return lot26::equal(r.resistance.ohms,{84,173000000})&&lot26::equal(r.conductance.siemens,{173000000,84});
 return false;
}
constexpr bool calculate(const unsigned (&b)[5],Connection mode,Result& out){
 Result z{};if(!calci(b,mode,z)||!calcu(b,mode,z))return false;out=z;return true;
}
inline constexpr bool RELEASE_HOLD=true;
// Assigned electrical resistance unit, not chemical bond property or thermal resistance.
}
