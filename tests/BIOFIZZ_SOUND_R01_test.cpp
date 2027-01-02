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
#include "../shared/BIOFIZZ/BIOFIZZ_SOUND_R01.hpp"
namespace {
namespace A=SWE::BIOFIZZ::SOUND_R01;namespace M=A::M;using W=M::W;using U=M::U;
struct Case {U a,b,h,l;};
constexpr Case cases[]={
 {0x0ULL,0x0ULL,0x0ULL,0x0ULL},
 {0x0ULL,0x1ULL,0x0ULL,0x0ULL},
 {0x0ULL,0x2ULL,0x0ULL,0x0ULL},
 {0x0ULL,0xffffffffULL,0x0ULL,0x0ULL},
 {0x0ULL,0x100000000ULL,0x0ULL,0x0ULL},
 {0x0ULL,0x8000000000000000ULL,0x0ULL,0x0ULL},
 {0x0ULL,0xffffffffffffffffULL,0x0ULL,0x0ULL},
 {0x1ULL,0x0ULL,0x0ULL,0x0ULL},
 {0x1ULL,0x1ULL,0x0ULL,0x1ULL},
 {0x1ULL,0x2ULL,0x0ULL,0x2ULL},
 {0x1ULL,0xffffffffULL,0x0ULL,0xffffffffULL},
 {0x1ULL,0x100000000ULL,0x0ULL,0x100000000ULL},
 {0x1ULL,0x8000000000000000ULL,0x0ULL,0x8000000000000000ULL},
 {0x1ULL,0xffffffffffffffffULL,0x0ULL,0xffffffffffffffffULL},
 {0x2ULL,0x0ULL,0x0ULL,0x0ULL},
 {0x2ULL,0x1ULL,0x0ULL,0x2ULL},
 {0x2ULL,0x2ULL,0x0ULL,0x4ULL},
 {0x2ULL,0xffffffffULL,0x0ULL,0x1fffffffeULL},
 {0x2ULL,0x100000000ULL,0x0ULL,0x200000000ULL},
 {0x2ULL,0x8000000000000000ULL,0x1ULL,0x0ULL},
 {0x2ULL,0xffffffffffffffffULL,0x1ULL,0xfffffffffffffffeULL},
 {0xffffffffULL,0x0ULL,0x0ULL,0x0ULL},
 {0xffffffffULL,0x1ULL,0x0ULL,0xffffffffULL},
 {0xffffffffULL,0x2ULL,0x0ULL,0x1fffffffeULL},
 {0xffffffffULL,0xffffffffULL,0x0ULL,0xfffffffe00000001ULL},
 {0xffffffffULL,0x100000000ULL,0x0ULL,0xffffffff00000000ULL},
 {0xffffffffULL,0x8000000000000000ULL,0x7fffffffULL,0x8000000000000000ULL},
 {0xffffffffULL,0xffffffffffffffffULL,0xfffffffeULL,0xffffffff00000001ULL},
 {0x100000000ULL,0x0ULL,0x0ULL,0x0ULL},
 {0x100000000ULL,0x1ULL,0x0ULL,0x100000000ULL},
 {0x100000000ULL,0x2ULL,0x0ULL,0x200000000ULL},
 {0x100000000ULL,0xffffffffULL,0x0ULL,0xffffffff00000000ULL},
 {0x100000000ULL,0x100000000ULL,0x1ULL,0x0ULL},
 {0x100000000ULL,0x8000000000000000ULL,0x80000000ULL,0x0ULL},
 {0x100000000ULL,0xffffffffffffffffULL,0xffffffffULL,0xffffffff00000000ULL},
 {0x8000000000000000ULL,0x0ULL,0x0ULL,0x0ULL},
 {0x8000000000000000ULL,0x1ULL,0x0ULL,0x8000000000000000ULL},
 {0x8000000000000000ULL,0x2ULL,0x1ULL,0x0ULL},
 {0x8000000000000000ULL,0xffffffffULL,0x7fffffffULL,0x8000000000000000ULL},
 {0x8000000000000000ULL,0x100000000ULL,0x80000000ULL,0x0ULL},
 {0x8000000000000000ULL,0x8000000000000000ULL,0x4000000000000000ULL,0x0ULL},
 {0x8000000000000000ULL,0xffffffffffffffffULL,0x7fffffffffffffffULL,0x8000000000000000ULL},
 {0xffffffffffffffffULL,0x0ULL,0x0ULL,0x0ULL},
 {0xffffffffffffffffULL,0x1ULL,0x0ULL,0xffffffffffffffffULL},
 {0xffffffffffffffffULL,0x2ULL,0x1ULL,0xfffffffffffffffeULL},
 {0xffffffffffffffffULL,0xffffffffULL,0xfffffffeULL,0xffffffff00000001ULL},
 {0xffffffffffffffffULL,0x100000000ULL,0xffffffffULL,0xffffffff00000000ULL},
 {0xffffffffffffffffULL,0x8000000000000000ULL,0x7fffffffffffffffULL,0x8000000000000000ULL},
 {0xffffffffffffffffULL,0xffffffffffffffffULL,0xfffffffffffffffeULL,0x1ULL}
};
constexpr bool limbs() noexcept {
 for(const auto& c:cases){
  const auto p=M::product(c.a,c.b);
  if(p.high!=c.h||p.low!=c.l)return false;
 }
 const auto a=M::dobe({6ULL,4ULL}),b=M::dobe({4ULL,6ULL}),c=M::dobe({M::MAX,M::MAX});
 return a.real_magnitude.low==20ULL&&a.imaginary_low128.low==48ULL&&a.fits_complex_u64_pair&&
 !a.real_negative&&b.real_negative&&b.real_magnitude.low==20ULL&&
 c.real_magnitude.high==0ULL&&c.real_magnitude.low==0ULL&&c.imaginary_bit128&&
 c.imaginary_low128.high==0xfffffffffffffffcULL&&c.imaginary_low128.low==2ULL&&!c.fits_complex_u64_pair;
}
static_assert(limbs());
constexpr bool mathematics() noexcept {
 M::PowerLadder p{};U mask=0ULL;
 for(W n=-100LL;n<=100LL;++n){
  if(!M::powers({n,1LL},p))return false;
  for(U i=0ULL;i<7ULL;++i){
   if(p.stage[i].base.n!=n||p.stage[i].exponent!=(1ULL<<i))return false;
   if((n>=-1LL&&n<=1LL)&&(!p.stage[i].expanded_available||p.stage[i].expanded.n!=(i&&n==-1LL?1LL:n)))return false;
  }
 }
 if(!M::powers({2LL,1LL},p)||p.stage[5].expanded.n!=4294967296LL||p.stage[6].expanded_available)return false;
 if(M::powers({1LL,0LL},p)||p.base.n!=2LL)return false;
 for(U i=0ULL;i<=64ULL;++i)if(!M::low_mask(i,mask)||mask!=(i==64ULL?M::MAX:(1ULL<<i)-1ULL))return false;
 if(M::low_mask(65ULL,mask)||mask!=M::MAX)return false;
 constexpr U rates[]={44100ULL,48000ULL,96000ULL};
 M::Schedule s{};
 for(U rate:rates)for(U n=0ULL;n<=128ULL;++n)for(U l=1ULL;l<=16ULL;++l){
  if(!M::schedule(n,l,rate,s)||s.work_per_second!=n*rate||
   (s.slots?((s.slots-1ULL)*l+s.last!=n||!s.last||s.last>l):n!=0ULL)||
   s.slot_time_d!=rate*s.slots)return false;
 }
 if(!M::schedule(128ULL,9ULL,44100ULL,s)||s.slots!=15ULL||s.last!=2ULL||s.work_per_second!=5644800ULL)return false;
 if(M::schedule(129ULL,9ULL,44100ULL,s)||s.voices!=128ULL)return false;
 M::Modulation m{};
 constexpr W tones[]={110LL,220LL,440LL,880LL};
 constexpr U phases[]={0ULL,48000ULL,96000ULL,192000ULL,288000ULL,383999ULL};
 for(W c:tones)for(W t=0LL;t<c;t+=7LL)for(U phase:phases)for(U k=0ULL;k<8ULL;++k){
  if(!M::modulation(c,t,239LL,phase,k,500ULL,m)||m.opposite!=-m.deviation||
    m.juice_difference!=4LL*c*m.deviation||m.frequency_plus+m.frequency_minus!=2LL*c||
    m.next_phase!=(phase+1912ULL)%384000ULL)return false;
 }
 if(!M::modulation(880LL,528LL,239LL,96000ULL,2ULL,500ULL,m)||
 m.deviation!=528LL||m.juice_difference!=1858560LL)return false;
 return !M::modulation(880LL,528LL,0LL,96000ULL,2ULL,500ULL,m)&&m.deviation==528LL;
}
bool frames() noexcept {
 A::Frame in{};A::Output out{};
 in.index=42ULL;in.rate=44100ULL;in.lanes=9ULL;in.count=128ULL;
 for(U i=0ULL;i<128ULL;++i)in.voices[i]={i+1ULL,42ULL,44100ULL,1000LL,2000LL,1000LL,1000LL,500ULL};
 for(U n=0ULL;n<=128ULL;++n){
  if(!M::low_mask(n>64ULL?64ULL:n,in.enabled[0])||!M::low_mask(n>64ULL?n-64ULL:0ULL,in.enabled[1]))return false;
  if(!A::mix(in,out)||out.schedule.voices!=n||out.x_pcm!=0LL||out.y_pcm!=(n?1500LL:0LL))return false;
  for(U i=0ULL;i<n;++i)if(out.contributions[i].slot!=i/9ULL||out.contributions[i].lane!=i%9ULL)return false;
 }
 if(out.schedule.slots!=15ULL||out.schedule.last!=2ULL)return false;
 in.voices[127].rate=48000ULL;if(A::mix(in,out)||out.schedule.voices!=128ULL)return false;
 in.voices[127].rate=44100ULL;in.voices[127].source=1ULL;
 if(A::mix(in,out)||out.schedule.voices!=128ULL)return false;
 in.voices[127].source=128ULL;in.lanes=0ULL;if(A::mix(in,out))return false;
 in.lanes=10ULL;in.count=68ULL;in.enabled[1]=15ULL;
 if(!A::mix(in,out)||out.schedule.slots!=7ULL||out.schedule.last!=8ULL)return false;
 in.count=1ULL;in.enabled[0]=1ULL;in.enabled[1]=0ULL;
 in.voices[0]={1ULL,42ULL,44100ULL,-32768LL,-32768LL,1000LL,-1000LL,0ULL};
 // Explicit PCM range rejection, never clip or wrap +32768.
 if(A::mix(in,out)||out.schedule.voices!=68ULL)return false;
 A::Control c{};A::Tone tone{};A::Voice v{};
 c.oscillator.reference_source=1ULL;c.oscillator.shadow_source=2ULL;c.oscillator.profile_source=3ULL;
 c.oscillator.observed=31ULL;c.oscillator.clock={42ULL,96000ULL};
 c.oscillator.command={880LL,528LL,4ULL};c.twang=528LL;c.register_hz=239LL;c.register_phase=96000ULL;c.blend=500ULL;
 if(!A::generate(c,tone)||!A::voice(tone,8ULL,1000LL,1000LL,v)||v.rate!=48000ULL||
 v.reference!=32767LL||v.shadow!=-32768LL)return false;
 c.reverse=true;c.oscillator.command.deviation_hz=-528LL;
 if(!A::generate(c,tone)||tone.oscillator.oscillator.fm_hz!=352LL)return false;
 c.oscillator.observed=15ULL;
 if(!A::generate(c,tone)||A::voice(tone,8ULL,1000LL,1000LL,v))return false;
 return true;
}
}
int main(){
 volatile U run=1ULL;if(run!=1ULL)return 1;
 if(!limbs())return 2;
 if(!mathematics())return 3;
 if(!frames())return 4;
 return 0;
}
