#pragma once
// SPDX-License-Identifier: 0BSD
#include "ELECTROTHERMAL_R23.hpp"
namespace milletstoned::lot35 {
namespace L=lot34;namespace K=lot28;namespace O=lot26;
using Ratio=L::Ratio;using U=L::U;
enum class ExecutionRole {shader,processor};
inline constexpr ExecutionRole CALCI_ROLE=ExecutionRole::shader,CALCU_ROLE=ExecutionRole::processor;
static_assert(CALCI_ROLE!=CALCU_ROLE);
struct Bank {L::Topology topology{};L::PentaOhm cells[5]{};};
struct BankResult {L::PentaOhm equivalent{};L::Energy stored{};L::Duration tau{};};
constexpr bool calci_bank(const Bank& b,L::Voltage v,BankResult& out){
 if(!L::permitted(L::Component::capacitor,b.topology)||!v.volts.d)return false;
 Ratio sum{0,1};
 for(const auto& c:b.cells){
 if(!K::positive(c.farads))return false;
 Ratio term=c.farads,z{};
 if(b.topology==L::Topology::series&&!K::divide({1,1},term,term))return false;
 if(!K::add(sum,term,z))return false;sum=z;
 }
 BankResult z{};
 if(b.topology==L::Topology::series){if(!K::divide({1,1},sum,z.equivalent.farads))return false;}
 else z.equivalent={sum};
 if(!L::stored(z.equivalent,v,z.stored)||!L::rc({{1,50000}},z.equivalent,z.tau))return false;
 out=z;return true;
}
// Independent component charge/voltage and energy accounting.
constexpr bool calcu_bank(const Bank& b,L::Voltage v,const BankResult& z){
 if(!L::permitted(L::Component::capacitor,b.topology)||!v.volts.d||!K::positive(z.equivalent.farads))return false;
 Ratio q{},sum{0,1},energy{0,1},tau{};
 if(!K::multiply(z.equivalent.farads,v.volts,q))return false;
 for(const auto& c:b.cells){
 if(!K::positive(c.farads))return false;
 Ratio cv=v.volts,cq=q,term{},e{},next{};
 if(b.topology==L::Topology::series){if(!K::divide(q,c.farads,cv)||!K::divide(z.equivalent.farads,c.farads,term))return false;}
 else {if(!K::multiply(c.farads,v.volts,cq)||!K::divide(c.farads,z.equivalent.farads,term))return false;}
 if(!K::add(sum,term,next))return false;sum=next;
 if(!K::multiply(cv,cq,e)||!K::multiply(e,{1,2},e)||!K::add(energy,e,next))return false;energy=next;
 }
 return O::equal(sum,{1,1})&&O::equal(energy,z.stored.joules)&&K::divide(z.equivalent.farads,{50000,1},tau)&&O::equal(tau,z.tau.seconds);
}
constexpr bool bank(const Bank& b,L::Voltage v,BankResult& out){
 BankResult z{};if(!calci_bank(b,v,z)||!calcu_bank(b,v,z))return false;out=z;return true;
}
inline constexpr bool RELEASE_HOLD=true;
// Ideal initially uncharged capacitors, series charge balance, parallel equal voltage.
// No hardware limits, leakage, ESR, balancing or actual shader execution qualified.
}
