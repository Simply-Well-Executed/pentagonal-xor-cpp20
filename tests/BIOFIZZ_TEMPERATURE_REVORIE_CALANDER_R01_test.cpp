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
#include "../shared/BIOFIZZ/BIOFIZZ_TEMPERATURE_REVORIE_CALANDER_R01.hpp"
namespace {
namespace B=SWE::BIOFIZZ::TEMPERATURE_REVORIE_CALANDER_R01;
namespace X=B::X;using W=B::W;using U=B::U;
constexpr X::RECORD stamp(U datum,U sec) noexcept {
 return {{{1ULL,2ULL,3ULL,datum},5ULL,6ULL,X::ROLE::OBSERVATION},
  {7ULL,8ULL,9ULL,X::SCALE::LOGICAL_ELAPSED},{sec,0ULL},true};
}
constexpr B::Input input(U cycle,W opening,W closing,U sec) noexcept {
 B::Input i{};i.cycle=cycle;i.opening_mk=opening;i.closing_mk=closing;
 i.begin=stamp(cycle,sec);i.end=stamp(cycle+1ULL,sec+1ULL);
 i.config={10ULL,11ULL,9ULL,3ULL};
 i.epoch={i.begin.basis,{2026ULL,12U,30U},12ULL,13ULL};
 i.arc={true,1000000LL,14ULL};i.note.length=2ULL;
 i.note.bytes[0]='O';i.note.bytes[1]='K';return i;
}
constexpr bool check(W mk) noexcept {
 B::Temperance t{};if(!B::convert(mk,t))return false;
 return t.kelvin.n==mk&&t.kelvin.d==1000LL&&t.celsius.n==mk-273150LL&&
  t.celsius.d==1000LL&&t.fahrenheit.d==5000LL&&
  5LL*t.fahrenheit.n==45LL*mk-11491750LL;
}
constexpr bool controls() noexcept {
 using D=B::Dial;
 if(B::successor(D::kelvin)!=D::fahrenheit||B::successor(D::fahrenheit)!=D::celsius||
  B::successor(D::celsius)!=D::revorie||B::successor(D::revorie)!=D::kelvin||
  B::successor(D::calander)!=D{}||B::predecessor(D::calander)!=D{})return false;
 D d=D::kelvin;
 for(W i=0LL;i<4LL;++i){if(B::predecessor(B::successor(d))!=d)return false;d=B::successor(d);}
 if(d!=D::kelvin||!check(0LL)||!check(273150LL)||!check(373150LL)||!check(B::MAX_MK))return false;
 B::Temperance hold{{123LL,1LL},{},{}};
 if(B::convert(-1LL,hold)||B::convert(B::MAX_MK+1LL,hold)||hold.kelvin.n!=123LL)return false;
 B::Journal j{};auto first=input(1ULL,293150LL,294150LL,86399ULL);
 if(!B::append(j,first)||j.count!=1ULL)return false;
 const auto& r=j.records[0];
 if(r.revorie.delta_mk!=1000LL||r.revorie.to_cycle!=2ULL||
  r.revorie.next_opening_mk!=294150LL||r.civil.civil.date.day!=31U||
  r.civil.civil.second!=0ULL||r.source.note.bytes[1]!='K')return false;
 B::E::Carry c{};
 if(!B::current_revorie(r,{1LL,1LL,3LL,4LL,{}},c)||!c.available||
  c.candidate.value.n!=255LL||c.candidate.value.d!=3LL)return false;
 if(B::current_revorie(r,{2LL,1LL,3LL,4LL,{}},c)||c.to_cycle!=2LL)return false;
 auto second=input(2ULL,294150LL,293000LL,86400ULL);
 auto bad=second;bad.opening_mk=1LL;
 if(B::append(j,bad)||j.count!=1ULL)return false;
 bad=second;bad.begin.basis.origin=99ULL;
 if(B::append(j,bad)||j.count!=1ULL)return false;
 bad=second;bad.note.length=129ULL;
 if(B::append(j,bad)||j.count!=1ULL)return false;
 bad=second;bad.note.bytes[127]=1U;
 if(B::append(j,bad)||j.count!=1ULL)return false;
 bad=second;bad.arc={false,1LL,0ULL};
 if(B::append(j,bad)||j.count!=1ULL)return false;
 bad=second;bad.end.elapsed=bad.begin.elapsed;
 if(B::append(j,bad)||j.count!=1ULL)return false;
 bad=second;bad.config.revision=99ULL;
 if(B::append(j,bad)||j.count!=1ULL)return false;
 if(!B::append(j,second)||j.count!=2ULL||j.records[1].revorie.delta_mk!=-1150LL||
  j.records[0].source.closing_mk!=294150LL||B::append(j,second))return false;
 for(U n=3ULL;n<=B::CAPACITY;++n)
  if(!B::append(j,input(n,293000LL,293000LL,86398ULL+n)))return false;
 if(j.count!=B::CAPACITY||B::append(j,input(9ULL,293000LL,293000LL,86407ULL)))return false;
 B::Record terminal{};
 return B::make(input(B::MAX_CYCLE,0LL,0LL,0ULL),terminal)&&
  !terminal.revorie.available&&terminal.revorie.delta_mk==0LL;
}
static_assert(controls());
}
int main(){
 if(!B::RELEASE_HOLD||B::NATIVE_QUALIFIED||B::PHYSICAL_QUALIFIED||
  B::DURABLE_QUALIFIED||B::INDEPENDENT_PENCE)return 30;
 if(!controls())return 1;
 for(W mk=0LL;mk<=B::MAX_MK;mk+=1000LL)if(!check(mk))return 2;
 return 0;
}
