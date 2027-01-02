/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
namespace T=M::T;
using U=M::U;using F=M::Wireless;using O=M::Operation;
static_assert(sizeof(U)==8);
static_assert(U(F::n)==1ULL&&U(F::g)==2ULL&&U(F::b)==3ULL&&
 U(F::a)==4ULL&&U(F::ac)==5ULL);
constexpr U HI=1ULL<<63ULL;
constexpr U MAX=~0ULL;
constexpr U domain[9]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,6ULL,HI,MAX};
// Literal table indexed by ordered domain positions. Zero means reject.
// It is not populated from either function under test.
constexpr U oracle[9][9]={
 {},{0ULL,0ULL,4ULL,5ULL},{},{},{},{},{},{},{}
};
constexpr T::PhaseRoute phase_seeds[6]={
 {},
 {F::n,F::g,F::a,false},
 {F::n,F::b,F::ac,false},
 {F::n,F::g,F::ac,true},
 {F::g,F::n,F::a,true},
 {static_cast<F>(MAX),static_cast<F>(HI),static_cast<F>(6ULL),true}
};
constexpr O mode_seeds[6]={O{},O::beacon_ka,O::beacon_ka,
 O::passive_k,static_cast<O>(6ULL),static_cast<O>(MAX)};
constexpr bool same(const T::PhaseRoute& a,const T::PhaseRoute& b) noexcept {
 return a.from==b.from&&a.to==b.to&&a.derived==b.derived&&
 a.numeric_defined==b.numeric_defined;
}
constexpr bool same(const M::Route& a,const M::Route& b) noexcept {
 return a.mode==b.mode&&same(a.phase,b.phase)&&a.has_phase==b.has_phase&&
 a.intentional_tx_model==b.intentional_tx_model;
}
constexpr bool direct(U s) noexcept {
 if(s>=6ULL)return false;
 for(U i=0ULL;i<9ULL;++i)for(U j=0ULL;j<9ULL;++j){
  const F from=static_cast<F>(domain[i]),to=static_cast<F>(domain[j]);
  const U expected=oracle[i][j];
  auto out=phase_seeds[s];
  const bool ok=T::keysvinline(from,to,out);
  if(ok!=(expected!=0ULL))return false;
  if(ok){
   const T::PhaseRoute want{from,to,static_cast<F>(expected),false};
   if(!same(out,want))return false;
  }else if(!same(out,phase_seeds[s]))return false;
 }
 return true;
}
constexpr bool beacon(U s) noexcept {
 if(s>=6ULL)return false;
 for(U h=0ULL;h<2ULL;++h)for(U t=0ULL;t<2ULL;++t){
  const M::Route seed{mode_seeds[s],phase_seeds[s],h!=0ULL,t!=0ULL};
  for(U i=0ULL;i<9ULL;++i)for(U j=0ULL;j<9ULL;++j){
   const F from=static_cast<F>(domain[i]),to=static_cast<F>(domain[j]);
   const U expected=oracle[i][j];
   auto out=seed;
   const bool ok=M::route(O::beacon_ka,from,to,out);
   if(ok!=(expected!=0ULL))return false;
   if(ok){
    const M::Route want{O::beacon_ka,{from,to,static_cast<F>(expected),false},true,true};
    if(!same(out,want))return false;
   }else if(!same(out,seed))return false;
  }
 }
 return true;
}
constexpr bool disposition() noexcept {
 return !T::KEYSVINLINE_NUMERIC_DEFINED&&!T::TONAR_NUMERIC_DEFINED&&
 !M::PHYSICAL_RF_VERIFIED&&T::RELEASE_HOLD&&M::RELEASE_HOLD&&
 !T::NATIVE_QUALIFIED&&!M::NATIVE_QUALIFIED&&
 !T::INDEPENDENT_PENCE&&!M::INDEPENDENT_PENCE;
}
static_assert(disposition());
static_assert(direct(0ULL)&&beacon(0ULL));
static_assert(direct(1ULL)&&beacon(1ULL));
static_assert(direct(2ULL)&&beacon(2ULL));
static_assert(direct(3ULL)&&beacon(3ULL));
static_assert(direct(4ULL)&&beacon(4ULL));
static_assert(direct(5ULL)&&beacon(5ULL));
}
int main(){
 if(!disposition())return 1;
 volatile U start=0ULL;
 const U first=start%6ULL;
 for(U i=0ULL;i<6ULL;++i){
  const U s=(first+i)%6ULL;
  if(!direct(s))return 2;
  if(!beacon(s))return 3;
 }
 return 0;
}
