// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_HERTZMARK.hpp"
namespace H=GLONASS::RADIANT::HERTZMARK;
namespace C=GLONASS::RADIANT::CALCI;
using U=H::U;
constexpr C::Exact integer(unsigned n) noexcept {
 C::Exact x{};x.numerator.limb[0]=n;return x;
}
constexpr bool oracle() noexcept {
 const unsigned rates[]={1,30,60,144,10000};
 for(auto rate:rates){
  H::State s{};
  if(!H::initialize(1,{{rate}},{17},s))return false;
  U elapsed=0,prev=0;
  for(unsigned i=1;i<=1000;++i){
   elapsed+=U(i)*1234567;
   const U numerator=elapsed*rate; // bounded independent integer oracle
   const U total=numerator/1000000000ULL;
   const U remainder=numerator%1000000000ULL;
   H::Receipt r{};
   if(!H::advance(s,1,{17+elapsed},2,s,r)||
      r.due!=total-prev||r.total!=total||r.remainder!=remainder||
      r.missed!=(r.due>2?r.due-2:0)||s.events!=total)return false;
   prev=total;
  }
 }
 return true;
}
constexpr bool negative_and_boundary() noexcept {
 H::State s{};H::Receipt r{};
 if(!H::initialize(1,{{60}},{0},s)||
 !H::advance(s,1,{16666666},0,s,r)||r.due!=0||
 !H::advance(s,1,{16666667},0,s,r)||r.due!=1||r.remainder!=20||r.missed!=1)return false;
 if(H::advance(s,2,{16666668},0,s,r)||
 H::advance(s,1,{16666666},0,s,r)||s.last.ns!=16666667||r.remainder!=20)return false;
 auto corrupt=s;++corrupt.events;
 if(H::advance(corrupt,1,{16666668},0,s,r)||s.events!=1)return false;
 H::State big{};
 if(!H::initialize(2,{{10000}},{0},big)||
 !H::advance(big,2,{~U{0}},0,big,r))return false;
 // With 64-bit nanoseconds and rate <=10000, due-count overflow is
 // unreachable in a valid fixed epoch. Test boundary without inventing one.
 return r.total==184467440737095ULL&&r.remainder==516150000ULL;
}
constexpr bool phase() noexcept {
 H::PhaseReceipt r{};
 C::PhaseLaw law{{integer(2)},{integer(3)},{integer(1)}};
 if(H::phase_interval(law,{10},{1000000010ULL},{3000000010ULL},r)!=C::State::EXACT||
 !C::J::equal(r.begin.phase.value,false,6,1)||
 !C::J::equal(r.end.phase.value,false,28,1)||
 !C::J::equal(r.delta.value,false,22,1))return false;
 return H::phase_interval(law,{10},{9},{11},r)==C::State::UNDEFINED&&
 C::J::equal(r.delta.value,false,22,1);
}
int main(){
 if(!oracle())return 1;
 if(!negative_and_boundary())return 2;
 if(!phase())return 3;
 return 0;
}
