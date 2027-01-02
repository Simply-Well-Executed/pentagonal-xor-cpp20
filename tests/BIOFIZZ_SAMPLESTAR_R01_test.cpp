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
#include "../shared/BIOFIZZ/BIOFIZZ_SAMPLESTAR_R01.hpp"
namespace {
namespace A=SWE::BIOFIZZ::SAMPLESTAR_R01;
namespace M=A::M;namespace G=A::G;namespace T=G::A::T;
using W=M::W;using U=M::U;
constexpr bool gates() noexcept {
 M::Gate g{};
 for(U observed=0ULL;observed<=31ULL;++observed)for(U passed=0ULL;passed<=31ULL;++passed){
  const auto before=g;
  U missing=0ULL,failed=0ULL;bool invalid=false;
  for(U i=0ULL;i<5ULL;++i){
   const U bit=1ULL<<i;
   if(!(observed&bit)){missing+=bit;if(passed&bit)invalid=true;}
   else if(!(passed&bit))failed+=bit;
  }
  const bool ok=M::pentagonal_and(observed,passed,g);
  if(ok==invalid)return false;
  if(invalid){
   if(g.observed!=before.observed||g.passed!=before.passed||g.failed!=before.failed||
      g.missing!=before.missing||g.state!=before.state)return false;
  }else if(g.observed!=observed||g.passed!=passed||g.failed!=failed||g.missing!=missing||
   g.state!=(failed?M::State::fail:missing?M::State::hold:M::State::pass))return false;
 }
 return !M::pentagonal_and(32ULL,0ULL,g)&&!M::pentagonal_and(31ULL,32ULL,g)&&g.state==M::State::pass;
}
constexpr W absolute(W x) noexcept {return x<0LL?-x:x;}
constexpr bool samples() noexcept {
 M::Sample s{};
 for(W a=-1000000LL;a<=1000000LL;a+=1000LL){
  const U i=static_cast<U>(a+1000000LL)/1000ULL;
  if(!M::sample(a,i,110ULL,48000ULL,s))return false;
  const W ideal=a*(a<0LL?32768LL:32767LL);
  const W e=ideal-s.pcm*1000000LL;
  if(s.amplitude_millionths!=a||s.scaled_n!=ideal||s.residual_n!=e||
     absolute(e)>500000LL||(absolute(e)==500000LL&&s.pcm%2LL==0LL)||
     s.original_seconds.n!=i||s.original_seconds.d!=48000ULL||
     s.scheduled_seconds.n!=i+110ULL||s.scheduled_seconds.d!=48000ULL||
     s.pcm< -32768LL||s.pcm>32767LL)return false;
 }
 if(!M::sample(500000LL,48000ULL,110ULL,48000ULL,s)||s.pcm!=16383LL||s.residual_n!=500000LL||
    !M::sample(-500000LL,48000ULL,0ULL,48000ULL,s)||s.pcm!=-16384LL||s.residual_n!=0LL||
    !M::sample(0LL,~U(0),0ULL,48000ULL,s)||s.scheduled!=~U(0))return false;
 return !M::sample(1000001LL,0ULL,0ULL,48000ULL,s)&&
 !M::sample(-1000001LL,0ULL,0ULL,48000ULL,s)&&
 !M::sample(0LL,~U(0),1ULL,48000ULL,s)&&
 !M::sample(0LL,0ULL,0ULL,44100ULL,s)&&s.scheduled==~U(0);
}
constexpr A::Request base() noexcept {
 A::Request r{};
 r.pyramid.exchange={1ULL,{21ULL,22ULL,23ULL},23LL,{T::Pole::north,T::Pole::south,T::Pole::east},
 T::Operation::beacon_ka,T::Wireless::n,T::Wireless::g,
 {1ULL,1ULL,2ULL,{11ULL,12ULL,13ULL,14ULL},
 {{1LL,0LL,1LL},{0LL,1LL,1LL},{1LL,1LL},45LL},
 45LL,2LL,{0LL,1LL},0LL,1000000LL,true}};
 r.pyramid.biofizz_source=24ULL;r.pyramid.ggnore_source=25ULL;
 r.pyramid.half_side=40LL;r.pyramid.height=60LL;r.pyramid.closure=G::Closure::ggnore;
 r.sample_source=31ULL;r.reference_source=32ULL;r.profile_source=33ULL;
 r.sound_observed=31ULL;r.face_observed=31ULL;r.amplitude=500000LL;r.expected_pcm=16383LL;
 r.sample_index=48000ULL;r.delay=110ULL;r.rate=48000ULL;
 return r;
}
constexpr bool integrated() noexcept {
 A::Witness w{};
 for(U scenario=0ULL;scenario<8ULL;++scenario)for(U mask=0ULL;mask<=31ULL;++mask){
  auto r=base();r.face_observed=mask;U unavailable=0ULL,bad=0ULL;
  switch(scenario){
   case 1ULL:r.expected_pcm=16384LL;bad=4ULL;break;
   case 2ULL:r.pyramid.exchange.operation=T::Operation::passive_k;
    r.pyramid.exchange.from=T::Wireless{};r.pyramid.exchange.to=T::Wireless{};bad=2ULL;break;
   case 3ULL:r.sound_observed=15ULL;unavailable=5ULL;break;
   case 4ULL:r.profile.resistance_ohm=999;unavailable=4ULL;bad=1ULL;break;
   case 5ULL:r.pyramid.closure=G::Closure::open;bad=16ULL;break;
   case 6ULL:r.pyramid.exchange.coordination.mirror_slope={1LL,3LL};bad=4ULL;break;
   case 7ULL:r.pyramid.exchange.coordination.listening=false;bad=4ULL;break;
   default:break;
  }
  const U observed=mask&~unavailable,failed=observed&bad,passed=observed&~bad;
  const auto expected=failed?M::State::fail:observed!=31ULL?M::State::hold:M::State::pass;
  if(!A::evaluate(r,w)||w.five_faces.observed!=observed||w.five_faces.failed!=failed||
    w.five_faces.passed!=passed||w.five_faces.missing!=(31ULL&~observed)||
    w.five_faces.state!=expected||w.candidate_ready!=(expected==M::State::pass)||
    w.codec_available!=(scenario!=3ULL&&scenario!=4ULL)||w.reference_matches!=(scenario!=1ULL)||
    w.sample.pcm!=16383LL||w.sample.scheduled!=48110ULL||w.pyramid.pyramid.volume.n!=384000LL||
    w.pyramid.pyramid.volume.d!=3LL||w.pyramid.actors.sixndy.numeric_defined||
    w.pyramid.actors.sixndy.source!=23ULL||w.payload_authorized||w.physical_capture)return false;
  if(w.codec_available&&(w.codec_restored!=16383LL||w.codec_base+w.codec_residual!=16383LL||
      w.bytes.byte[0]!=255||w.bytes.byte[1]!=63))return false;
 }
 auto r=base();if(!A::evaluate(r,w)||!w.candidate_ready)return false;
 const auto retained=[&]() constexpr noexcept {return w.candidate_ready&&w.source.sample_source==31ULL&&
  w.sample.pcm==16383LL&&w.pyramid.actors.sixndy.source==23ULL;};
 r.reference_source=31ULL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.profile_source=23ULL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.sample_source=11ULL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.face_observed=32ULL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.sound_observed=32ULL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.expected_pcm=32768LL;if(A::evaluate(r,w)||!retained())return false;
 r=base();r.rate=44100ULL;return !A::evaluate(r,w)&&retained();
}
constexpr bool anchors() noexcept {
 M::Sample s{};M::Gate g{};
 return M::sample(500000LL,0ULL,0ULL,48000ULL,s)&&s.pcm==16383LL&&
 M::pentagonal_and(31ULL,31ULL,g)&&g.state==M::State::pass&&
 M::pentagonal_and(15ULL,15ULL,g)&&g.state==M::State::hold;
}
static_assert(anchors());
static_assert(!A::ANALOG_CAPTURE&&!A::ACOUSTIC_QUALIFIED&&A::RELEASE_HOLD);
}
int main(){
 volatile U run=1ULL;if(run!=1ULL)return 1;
 if(!gates())return 2;
 if(!samples())return 3;
 if(!integrated())return 4;
 return 0;
}
