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
#include "../shared/BIOFIZZ/BIOFIZZ_TEMPERATURE_ARC_INTEGRATION_R02.hpp"
namespace {
namespace R=SWE::BIOFIZZ::TEMPERATURE_ARC_INTEGRATION_R02;
namespace B=R::B;namespace X=R::X;using W=R::W;using U=R::U;
constexpr X::RECORD stamp(U datum,U sec,U fs=0ULL) noexcept {
 return {{{1ULL,2ULL,3ULL,datum},5ULL,6ULL,X::ROLE::OBSERVATION},
  {7ULL,8ULL,9ULL,X::SCALE::LOGICAL_ELAPSED},{sec,fs},true};
}
constexpr B::Input input(U cycle,W opening,W closing,U sec) noexcept {
 B::Input i{};i.cycle=cycle;i.opening_mk=opening;i.closing_mk=closing;
 i.begin=stamp(cycle,sec);i.end=stamp(cycle+1ULL,sec+1ULL);
 i.config={10ULL,11ULL,9ULL,3ULL};
 i.epoch={i.begin.basis,{2026ULL,12U,30U},12ULL,13ULL};
 i.note.length=1ULL;i.note.bytes[0]='A';return i;
}
constexpr R::Trace trace() noexcept {
 R::Trace t{};t.source=21ULL;t.count=2ULL;
 t.segments[0]={1300000LL,750LL,22ULL};
 t.segments[1]={-100000LL,250LL,23ULL};return t;
}
constexpr bool controls() noexcept {
 R::Integral e{};auto t=trace();
 if(!R::integrate(t,e)||e.milliseconds!=1000LL||e.microjoules!=950000000LL)return false;
 auto i=input(1ULL,333000LL,348000LL,86399ULL);
 W ms=0LL;
 if(!R::duration(stamp(1ULL,0ULL,999000000000000ULL),stamp(2ULL,1ULL,0ULL),ms)||ms!=1LL)return false;
 if(R::duration(stamp(1ULL,0ULL),stamp(2ULL,0ULL,1ULL),ms)||ms!=1LL)return false;
 R::Journal j{};
 if(!R::append(j,i,t)||!R::verify(j)||j.thermal.count!=1ULL)return false;
 const auto& r=j.thermal.records[0];
 if(r.source.arc.microjoules!=950000000LL||r.revorie.delta_mk!=15000LL||
  r.revorie.next_opening_mk!=348000LL||r.civil.civil.date.day!=31U||
  j.traces[0].segments[1].source!=23ULL)return false;
 auto next=input(2ULL,348000LL,349000LL,86400ULL);
 auto bad=t;bad.segments[1].milliseconds=249LL;
 if(R::append(j,next,bad)||j.thermal.count!=1ULL)return false;
 bad=t;bad.segments[2].source=24ULL;
 if(R::append(j,next,bad)||j.thermal.count!=1ULL)return false;
 bad=t;bad.segments[0].milliwatts=R::MAX_MW+1LL;
 if(R::append(j,next,bad)||j.thermal.count!=1ULL)return false;
 auto wrong=next;wrong.arc={true,950000001LL,21ULL};
 if(R::append(j,wrong,t)||j.thermal.count!=1ULL)return false;
 j.thermal.records[0].revorie.delta_mk=0LL;
 if(R::verify(j)||R::append(j,next,t)||j.thermal.count!=1ULL)return false;
 j.thermal.records[0].revorie.delta_mk=15000LL;
 j.traces[0].segments[0].milliwatts=1LL;
 if(R::verify(j)||R::append(j,next,t)||j.thermal.count!=1ULL)return false;
 j.traces[0]=t;
 if(!R::append(j,next,t)||!R::verify(j)||j.thermal.count!=2ULL)return false;
 R::CurrentView v{};
 if(!R::theta_view({true,1LL,1LL,{-8000LL,1LL}},v)||v.unit!=R::CurrentUnit::amp||
  v.displayed.n!=-8000LL||v.displayed.d!=1000LL||v.source.milliamp.d!=1LL)return false;
 if(!R::theta_view({true,1LL,1LL,{8000LL,2LL}},v)||v.unit!=R::CurrentUnit::milliamp)return false;
 if(!R::theta_view({true,1LL,1LL,{-8001LL,2LL}},v)||v.unit!=R::CurrentUnit::amp)return false;
 if(R::theta_view({},v)||v.source.milliamp.n!=-8001LL)return false;
 R::Tersile p{};
 if(!R::tersile(1227789LL,p)||p.target_mw!=1300000LL||p.residual_mw!=72211LL)return false;
 if(!R::tersile(1300000LL,p)||p.residual_mw!=0LL||
  R::tersile(-1LL,p)||p.actual_mw!=1300000LL)return false;
 return true;
}
static_assert(controls());
}
int main(){
 if(!R::RELEASE_HOLD||R::NATIVE_QUALIFIED||R::PHYSICAL_QUALIFIED||
    R::DURABLE_QUALIFIED||R::INDEPENDENT_PENCE)return 30;
 if(!controls())return 1;
 for(W n=-16000LL;n<=16000LL;++n){
  R::CurrentView v{};
  if(!R::theta_view({true,1LL,1LL,{n,2LL}},v))return 2;
  if(v.unit!=(n>8000LL||n<-8000LL?R::CurrentUnit::amp:R::CurrentUnit::milliamp))return 3;
  if(v.displayed.n!=n||v.displayed.d!=(v.unit==R::CurrentUnit::amp?2000LL:2LL))return 4;
 }
 return 0;
}
