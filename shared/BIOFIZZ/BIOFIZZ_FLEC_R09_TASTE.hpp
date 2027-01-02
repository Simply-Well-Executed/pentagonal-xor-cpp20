/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_SOUNDSTAR.hpp"
// TASTE: three equally ranked artistic presets, not measured psychoacoustic optima.
// ORANGISHFRENCISH / Franchesica: project alias for organized/retarded scheduling.
namespace GLONASS::BIOFIZZ::FLEC_R09::TASTE {
namespace S=FLEC_R09::SOUNDSTAR;namespace B=FLEC_R01;
using B::L;using B::U;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,ACOUSTIC_QUALIFIED=false;
inline constexpr L SWEET_SPOT=19616;
inline constexpr unsigned RATE=S::RATE,N=4,ALL=15;
enum class STYLE:unsigned {FRANCHESICA,JUICE999,EPIC4092};
struct PRESET {STYLE style{};unsigned samples{};};
constexpr bool select(STYLE style,PRESET& out) noexcept {
 if(unsigned(style)>2)return false;
 constexpr unsigned delays[]={1090,999,4092};
 out={style,delays[unsigned(style)]};return true;
}
struct SECONDS {U numerator{},denominator{};};
constexpr bool delay_seconds(STYLE style,SECONDS& out) noexcept {
 PRESET p{};if(!select(style,p))return false;
 U a=p.samples,b=RATE;
 while(b){const U r=a%b;a=b;b=r;}
 out={p.samples/a,RATE/a};return true;
}
// Direct signed PCM16 little-endian oracle, independent of the compander byte writer.
constexpr bool linear_reference(L sample,S::PCM16& out) noexcept {
 if(sample<-32768||sample>32767)return false;
 const L u=sample<0?65536+sample:sample;
 out={{static_cast<unsigned char>(u%256),static_cast<unsigned char>(u/256)}};
 return true;
}
constexpr bool same(S::PCM16 a,S::PCM16 b) noexcept {
 return a.byte[0]==b.byte[0]&&a.byte[1]==b.byte[1];
}
struct WITNESS {unsigned code{};bool negative{};L base{},residual{},reconstructed{};S::PCM16 direct{},restored{};};
constexpr bool compare_sample(const S::PROFILE& p,unsigned observed,L expected,WITNESS& out) noexcept {
 S::COMP c{};WITNESS w{};
 if(!linear_reference(expected,w.direct)||!S::compress(p,observed,expected,c)||
 !S::expand_base(p,observed,c,w.base)||!B::recover(c.remainder,w.residual)||
 !S::restore(p,observed,c,w.reconstructed)||!S::write_pcm(w.reconstructed,w.restored)||
 w.reconstructed!=expected||!same(w.direct,w.restored))return false;
 w.code=c.code;w.negative=c.negative;out=w;return true;
}
// Four successive samples of one stream, NOT SAVON's four simultaneous channels.
struct SOURCE {B::CUSTODY key{};U first{};unsigned rate{};B::FRAME samples{};};
struct CELL {U original{},scheduled{};S::PCM16 bytes{};};
struct BLOCK {B::CUSTODY key{};STYLE style{};unsigned rate{};CELL cell[N]{};};
constexpr bool valid(const SOURCE& s) noexcept {
 return B::valid(s.key)&&s.rate==RATE&&B::valid(s.samples)&&s.first<=~U(0)-(N-1);
}
constexpr bool render(const S::PROFILE& p,unsigned observed,STYLE style,const SOURCE& src,BLOCK& out) noexcept {
 PRESET preset{};
 if(!valid(src)||!select(style,preset)||src.first>~U(0)-(N-1)-preset.samples)return false;
 BLOCK b{};b.key=src.key;b.style=style;b.rate=src.rate;
 for(unsigned i=0;i<N;++i){
  S::TIMING t{};WITNESS w{};
  if(!S::organize(src.first+i,preset.samples,t)||!compare_sample(p,observed,src.samples.x[i],w))return false;
  b.cell[i]={t.original,t.scheduled,w.restored};
 }
 out=b;return true;
}
struct REVIEW {unsigned byte_mismatch{},original_mismatch{},schedule_mismatch{};bool aligned_identical{},same_absolute_clock{};};
constexpr bool compare(const SOURCE& independent,STYLE expected,const BLOCK& observed,REVIEW& out) noexcept {
 PRESET preset{};
 if(!valid(independent)||!select(expected,preset)||independent.first>~U(0)-(N-1)-preset.samples||
 !B::same(independent.key,observed.key)||observed.style!=expected||observed.rate!=independent.rate)return false;
 REVIEW w{};w.same_absolute_clock=true;
 for(unsigned i=0;i<N;++i){
  S::PCM16 linear{};if(!linear_reference(independent.samples.x[i],linear))return false;
  const U original=independent.first+i,scheduled=original+preset.samples;
  if(!same(linear,observed.cell[i].bytes))w.byte_mismatch|=1u<<i;
  if(observed.cell[i].original!=original)w.original_mismatch|=1u<<i;
  if(observed.cell[i].scheduled!=scheduled)w.schedule_mismatch|=1u<<i;
  if(observed.cell[i].scheduled!=original)w.same_absolute_clock=false;
 }
 w.aligned_identical=!(w.byte_mismatch||w.original_mismatch||w.schedule_mismatch);
 w.same_absolute_clock=w.aligned_identical&&w.same_absolute_clock;
 out=w;return true;
}
constexpr bool fixture() noexcept {
 const S::PROFILE p{};WITNESS w{};SECONDS sec{};
 if(!compare_sample(p,S::ALL,SWEET_SPOT,w)||w.code!=617||w.base!=19584||w.residual!=32||
 w.direct.byte[0]!=0xa0||w.direct.byte[1]!=0x4c||!compare_sample(p,S::ALL,-SWEET_SPOT,w)||
 w.base!=-19584||w.residual!=-32||w.direct.byte[0]!=0x60||w.direct.byte[1]!=0xb3)return false;
 if(!delay_seconds(STYLE::FRANCHESICA,sec)||sec.numerator!=109||sec.denominator!=4800||
 !delay_seconds(STYLE::JUICE999,sec)||sec.numerator!=333||sec.denominator!=16000||
 !delay_seconds(STYLE::EPIC4092,sec)||sec.numerator!=341||sec.denominator!=4000)return false;
 SOURCE src{{1,2,3,4,5},48000,RATE,{{19616,-19616,0,32767}}};BLOCK b{};REVIEW v{};
 return render(p,S::ALL,STYLE::FRANCHESICA,src,b)&&compare(src,STYLE::FRANCHESICA,b,v)&&
 v.aligned_identical&&!v.same_absolute_clock&&b.cell[0].scheduled==49090;
}
static_assert(fixture()&&sizeof(BLOCK)<4096);
} // GLONASS::BIOFIZZ::FLEC_R09::TASTE
