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
#include "../shared/BIOFIZZ/BIOFIZZ_STARSONLYFLY_R01.hpp"
namespace {
namespace A=SWE::BIOFIZZ::STARSONLYFLY_R01;namespace M=A::M;
namespace G=A::A::G;namespace T=G::A::T;using U=M::U;using State=M::State;
constexpr bool lattice() noexcept {
 M::Constellation w{};
 U holds=0ULL,passes=0ULL,fails=0ULL;
 for(U i=0ULL;i<243ULL;++i){
  U x=i,observed=0ULL,passed=0ULL,failed=0ULL;
  State s[5]{};
  for(U j=0ULL;j<5ULL;++j){
   const U t=x%3ULL;x/=3ULL;s[j]=static_cast<State>(t);
   const U b=1ULL<<j;
   if(t)observed|=b;
   if(t==1ULL)passed|=b;
   if(t==2ULL)failed|=b;
  }
  const State expected=failed?State::fail:observed!=31ULL?State::hold:State::pass;
  if(!M::hypernion(s,w)||w.gate.state!=expected||w.gate.observed!=observed||
   w.gate.passed!=passed||w.gate.failed!=failed||w.gate.missing!=(31ULL&~observed))return false;
  for(U j=0ULL;j<5ULL;++j)if(w.face[j]!=s[j])return false;
  if(expected==State::fail)++fails;else if(expected==State::pass)++passes;else ++holds;
 }
 const auto prior=w.gate;
 State bad[5]={State::pass,State::hold,static_cast<State>(3ULL),State::pass,State::pass};
 return holds==31ULL&&passes==1ULL&&fails==211ULL&&!M::hypernion(bad,w)&&
 w.gate.observed==prior.observed&&w.gate.failed==prior.failed&&w.gate.state==prior.state;
}
static_assert(lattice());
constexpr A::Request base() noexcept {
 A::Request r{};r.cycle=1ULL;r.linked_voice=81ULL;
 auto& c=r.sound;
 c.oscillator.reference_source=41ULL;c.oscillator.shadow_source=42ULL;c.oscillator.profile_source=43ULL;
 c.oscillator.observed=31ULL;c.oscillator.clock={48000ULL,96000ULL};
 c.oscillator.command={880LL,528LL,4ULL};c.twang=528LL;c.register_hz=239LL;
 c.register_phase=96000ULL;c.blend=0ULL;
 auto& s=r.sample;
 s.pyramid.exchange={1ULL,{21ULL,22ULL,23ULL},23LL,{T::Pole::north,T::Pole::south,T::Pole::east},
 T::Operation::beacon_ka,T::Wireless::n,T::Wireless::g,
 {1ULL,1ULL,2ULL,{11ULL,12ULL,13ULL,14ULL},
 {{1LL,0LL,1LL},{0LL,1LL,1LL},{1LL,1LL},45LL},
 45LL,2LL,{0LL,1LL},0LL,1000000LL,true}};
 s.pyramid.biofizz_source=24ULL;s.pyramid.ggnore_source=25ULL;
 s.pyramid.half_side=40LL;s.pyramid.height=60LL;s.pyramid.closure=G::Closure::ggnore;
 s.sample_source=31ULL;s.reference_source=32ULL;s.profile_source=33ULL;
 s.sound_observed=31ULL;s.face_observed=31ULL;s.amplitude=1000000LL;s.expected_pcm=32767LL;
 s.sample_index=48000ULL;s.delay=110ULL;s.rate=48000ULL;
 r.frame.index=48000ULL;r.frame.rate=48000ULL;r.frame.count=1ULL;r.frame.lanes=10ULL;
 r.frame.enabled[0]=1ULL;r.frame.voices[0]={81ULL,48000ULL,48000ULL,32767LL,-32768LL,1000LL,1000LL,0ULL};
 auto& k=r.crypto;
 k.operand_source=51ULL;k.modulus_source=52ULL;k.selector_source=53ULL;k.reference_source=54ULL;
 k.operands.x.word[0]=5ULL;k.operands.y.word[0]=2ULL;k.modulus.word[0]=23ULL;
 k.bit=1ULL;k.observed=15ULL;k.reference.x.word[0]=10ULL;k.reference.y.word[0]=4ULL;
 return r;
}
bool integrated() noexcept {
 A::Witness w{};
 for(U i=0ULL;i<12ULL;++i){
  auto r=base();U failed=0ULL,missing=0ULL;
  switch(i){
   case 1ULL:r.sound.oscillator.observed=15ULL;missing=1ULL;break;
   case 2ULL:r.sound.oscillator.profile.resistance_ohm=999u;failed=1ULL;break;
   case 3ULL:r.sample.face_observed=15ULL;missing=2ULL;break;
   case 4ULL:r.sample.expected_pcm=32766LL;failed=2ULL;break;
   case 5ULL:r.frame.enabled[0]=0ULL;failed=4ULL;break;
   case 6ULL:r.frame.voices[0].shadow=-32767LL;failed=4ULL;break;
   case 7ULL:r.crypto.observed=7ULL;missing=16ULL;break;
   case 8ULL:r.crypto.observed=3ULL;missing=24ULL;break;
   case 9ULL:r.crypto.reference.y.word[0]=5ULL;failed=16ULL;break;
   case 10ULL:r.sound.oscillator.observed=15ULL;r.crypto.reference.y.word[0]=5ULL;missing=1ULL;failed=16ULL;break;
   case 11ULL:r.sample.sample_index=48001ULL;failed=2ULL;break;
   default:break;
  }
  const State expected=failed?State::fail:missing?State::hold:State::pass;
  if(!A::evaluate(r,w)||w.stars.gate.state!=expected||w.stars.gate.failed!=failed||
    w.stars.gate.missing!=missing||w.stars.gate.passed!=(31ULL&~(failed|missing))||
    w.candidate_ready!=(expected==State::pass)||w.authorized||w.physical_audio||
    w.sample.sample.pcm!=32767LL||w.tone.modulation.juice_difference!=1858560LL||
    w.frame.y_pcm!=(i==5ULL?0LL:32767LL))return false;
 }
 auto r=base();if(!A::evaluate(r,w)||!w.candidate_ready)return false;
 const auto retained=[&]() noexcept{return w.candidate_ready&&w.cycle==1ULL&&w.frame.y_pcm==32767LL&&
  w.crypto.step.after.x.word[0]==10ULL&&w.crypto.step.after.y.word[0]==4ULL;};
 r.cycle=0ULL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.linked_voice=0ULL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.crypto.bit=2ULL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.frame.rate=44100ULL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.sound.oscillator.command.deviation_hz=527LL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.sample.rate=44100ULL;return !A::evaluate(r,w)&&retained();
}
}
int main(){
 volatile U run=1ULL;if(run!=1ULL)return 1;
 if(!lattice())return 2;
 if(!integrated())return 3;
 return 0;
}
