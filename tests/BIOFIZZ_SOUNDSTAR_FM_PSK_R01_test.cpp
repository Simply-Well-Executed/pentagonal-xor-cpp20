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
#include "../shared/BIOFIZZ/BIOFIZZ_SOUNDSTAR_FM_PSK_R01.hpp"
namespace {
namespace A=SWE::BIOFIZZ::SOUNDSTAR_FM_PSK_R01;
namespace M=A::M;using W=M::W;using U=M::U;
constexpr bool sample_ok(const M::Sample& s,U phase) noexcept {
 if(s.phase!=phase||s.sine_d<=0LL||s.pcm< -32768LL||s.pcm>32767LL)return false;
 const W n=s.sine_n,d=s.sine_d;
 if(n< -d||n>d||d>184320000000LL)return false;
 const W scaled=n*(n<0LL?32768LL:32767LL),e=scaled-s.pcm*d;
 const W mag=e<0LL?-e:e;
 return s.residual_n==e&&2LL*mag<=d&&(2LL*mag!=d||s.pcm%2LL!=0LL);
}
constexpr bool anchors() noexcept {
 M::Sample s{};M::Witness w{};
 return M::render(0ULL,s)&&s.pcm==0LL&&M::render(96000ULL,s)&&s.pcm==32767LL&&
 M::render(192000ULL,s)&&s.pcm==0LL&&M::render(288000ULL,s)&&s.pcm==-32768LL&&
 M::step({0ULL,383999ULL},{880LL,120LL,4ULL},w)&&w.after.phase==7999ULL&&
 w.shadow.phase==191999ULL&&w.fm_hz==1000LL;
}
static_assert(anchors());
constexpr bool phase_grid() noexcept {
 M::Sample a{},b{};
 for(U p=0ULL;p<M::TURN;++p){
  if(!M::render(p,a)||!M::render((p+192000ULL)%M::TURN,b)||
     !sample_ok(a,p)||!sample_ok(b,(p+192000ULL)%M::TURN)||
     a.sine_n!=-b.sine_n||a.sine_d!=b.sine_d)return false;
 }
 return !M::render(M::TURN,a)&&a.phase==M::TURN-1ULL;
}
constexpr bool steps() noexcept {
 constexpr W tones[]={110LL,220LL,440LL,880LL};
 constexpr W shifts[]={-109LL,0LL,120LL,12000LL};
 constexpr U phases[]={0ULL,1ULL,48000ULL,96000ULL,192000ULL,288000ULL,383999ULL};
 M::Witness w{};
 for(W f:tones)for(W d:shifts)for(U k=0ULL;k<8ULL;++k)for(U p:phases){
  if(!M::step({17ULL,p},{f,d,k},w)||w.fm_hz!=f+d||w.after.index!=18ULL||
   w.after.phase!=(p+8ULL*U(f+d))%384000ULL||!sample_ok(w.reference,p)||
   !sample_ok(w.shadow,(p+48000ULL*k)%384000ULL))return false;
 }
 auto c=w.after;U phase=c.phase;
 // Frequency and key may change each tick; the FM clock must not reset.
 for(U i=0ULL;i<48000ULL;++i){
  const W d=i%2ULL?120LL:-120LL;
  if(!M::step(c,{880LL,d,i%8ULL},w))return false;
  phase=(phase+8ULL*U(880LL+d))%384000ULL;
  if(w.after.phase!=phase||w.after.index!=c.index+1ULL)return false;
  c=w.after;
 }
 if(!M::step({0ULL,0ULL},{880LL,0LL,0ULL},w))return false;
 return !M::step({0ULL,M::TURN},{880LL,0LL,0ULL},w)&&
 !M::step({~U(0),0ULL},{880LL,0LL,0ULL},w)&&
 !M::step({0ULL,0ULL},{880LL,0LL,8ULL},w)&&
 !M::step({0ULL,0ULL},{111LL,0LL,0ULL},w)&&
 !M::step({0ULL,0ULL},{110LL,-110LL,0ULL},w)&&
 !M::step({0ULL,0ULL},{880LL,12001LL,0ULL},w)&&w.after.index==1ULL;
}
constexpr bool integrated() noexcept {
 A::Request r{};r.reference_source=1ULL;r.shadow_source=2ULL;r.profile_source=3ULL;
 r.clock={17ULL,96000ULL};r.command={440LL,20LL,4ULL};
 A::Witness w{};
 for(U wrong=0ULL;wrong<2ULL;++wrong)for(U mask=0ULL;mask<32ULL;++mask){
  r.profile.resistance_ohm=wrong?999u:1000u;r.observed=mask;
  const auto expected=wrong&&(mask&16ULL)?A::S::S::STATE::FAIL:
   mask==31ULL?A::S::S::STATE::PASS:A::S::S::STATE::HOLD;
  if(!A::evaluate(r,w)||w.profile_state!=expected||
    w.codec_available!=(expected==A::S::S::STATE::PASS)||
    w.oscillator.reference.pcm!=32767LL||w.oscillator.shadow.pcm!=-32768LL||
    w.oscillator.after.phase!=99680ULL)return false;
  if(w.codec_available&&(w.reference.restored!=32767LL||w.shadow.restored!=-32768LL||
   w.reference.bytes.byte[0]!=255||w.reference.bytes.byte[1]!=127||
   w.shadow.bytes.byte[0]!=0||w.shadow.bytes.byte[1]!=128))return false;
 }
 r.profile.resistance_ohm=1000u;r.observed=31ULL;
 if(!A::evaluate(r,w)||!w.codec_available)return false;
 r.shadow_source=1ULL;if(A::evaluate(r,w)||!w.codec_available)return false;
 r.shadow_source=2ULL;r.observed=32ULL;return !A::evaluate(r,w)&&w.codec_available;
}
}
int main(){
 volatile U run=1ULL;if(run!=1ULL)return 1;
 if(!phase_grid())return 2;
 if(!steps())return 3;
 if(!integrated())return 4;
 return 0;
}
