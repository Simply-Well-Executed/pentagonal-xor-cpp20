/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_QUILT_R01.hpp"
#include "BIOFIZZ_MATH_SOUNDSTAR_FM_PSK_R01.hpp"
namespace SWE::BIOFIZZ::MATH_SOUND_R01 {
namespace Q=MATH_QUILT_R01;namespace F=MATH_SOUNDSTAR_FM_PSK_R01;
using W=long long;using U=unsigned long long;
static_assert(sizeof(W)==8&&sizeof(U)==8);
inline constexpr U MAX=~0ULL,MASK32=0xffffffffULL,VOICES=128ULL;
struct Wide {U high{},low{};};
// Exact full unsigned product using four 32-bit partial products, all in U64.
constexpr Wide product(U a,U b) noexcept {
 const U a0=a&MASK32,a1=a>>32ULL,b0=b&MASK32,b1=b>>32ULL;
 const U p=a0*b0,t=a1*b0+(p>>32ULL),v=(t&MASK32)+a0*b1;
 return {a1*b1+(t>>32ULL)+(v>>32ULL),((v&MASK32)<<32ULL)|(p&MASK32)};
}
constexpr bool less(Wide a,Wide b) noexcept {
 return a.high<b.high||(a.high==b.high&&a.low<b.low);
}
// Precondition a>=b, established by caller; no implicit unsigned wrap.
constexpr Wide subtract_ordered(Wide a,Wide b) noexcept {
 const bool borrow=a.low<b.low;
 return {a.high-b.high-U(borrow),borrow?(MAX-b.low)+a.low+1ULL:a.low-b.low};
}
struct ComplexWide {Wide real_magnitude{},imaginary_low128{};bool real_negative{},imaginary_bit128{},fits_complex_u64_pair{};};
// DOBE: full unsigned limb inputs; retain sign and the 129th imaginary bit.
constexpr ComplexWide dobe(Wide limbs) noexcept {
 const Wide h=product(limbs.high,limbs.high),l=product(limbs.low,limbs.low),
 p=product(limbs.high,limbs.low);
 const bool negative=less(h,l);
 const Wide re=negative?subtract_ordered(l,h):subtract_ordered(h,l);
 const Wide im={((p.high&0x7fffffffffffffffULL)<<1ULL)|(p.low>>63ULL),
                (p.low&0x7fffffffffffffffULL)<<1ULL};
 const bool top=(p.high>>63ULL)!=0ULL;
 // Both components must fit signed 64-bit to pack into a complex 128-bit pair.
 const U signed_limit=negative?0x8000000000000000ULL:0x7fffffffffffffffULL;
 return {re,im,negative,top,!top&&!re.high&&!im.high&&re.low<=signed_limit&&im.low<=0x7fffffffffffffffULL};
}
struct PowerLadder {Q::Ratio base{};Q::Power stage[7]{};};
// Preserve Q^1..Q^64 as exact factored rational even when expansion unavailable.
// Degree for a quadratic is twice exponent; it is not a channel count.
constexpr bool powers(Q::Ratio q,PowerLadder& out) noexcept {
 Q::Quilt old{};if(!Q::evaluate(q,old))return false;
 PowerLadder w{};w.base=q;w.stage[0]={q,1ULL,q,true};
 for(U i=1ULL;i<7ULL;++i){
  auto& p=w.stage[i];const auto& prev=w.stage[i-1ULL];
  p.base=q;p.exponent=1ULL<<i;
  if(prev.expanded_available){
   const W n=prev.expanded.n<0LL?-prev.expanded.n:prev.expanded.n;
   W a=0LL,b=0LL;
   if(Q::square(n,a)&&Q::square(prev.expanded.d,b)){p.expanded={a,b};p.expanded_available=true;}
  }
 }
 out=w;return true;
}
constexpr bool low_mask(U bits,U& out) noexcept {
 if(bits>64ULL)return false;
 out=bits==64ULL?MAX:(1ULL<<bits)-1ULL;return true;
}
struct Modulation {
 W carrier{},twang{},register_hz{},deviation{},opposite{},frequency_plus{},frequency_minus{},
 quadratic_plus{},quadratic_minus{},juice_difference{},deviation_residual{};
 U phase{},next_phase{},key{},blend{};
 F::Sample modulator{};
};
// At 48 kHz, render REGISTER using existing rational sine; round deviation once.
// Signed index is +/-twang/register_hz, retained by original controls.
constexpr bool modulation(W c,W t,W r,U phase,U key,U blend,Modulation& out) noexcept {
 if((c!=110LL&&c!=220LL&&c!=440LL&&c!=880LL)||t<0LL||t>=c||r<1LL||r>880LL||
 phase>=F::TURN||key>7ULL||blend>1000ULL)return false;
 Modulation w{};w.carrier=c;w.twang=t;w.register_hz=r;w.phase=phase;w.key=key;w.blend=blend;
 if(!F::render(phase,w.modulator))return false;
 const W raw=t*w.modulator.sine_n,d=w.modulator.sine_d,mag=raw<0LL?-raw:raw;
 W n=mag/d;const W rem=mag%d;
 if(2LL*rem>d||(2LL*rem==d&&n%2LL==0LL))++n;
 if(raw<0LL)n=-n;
 w.deviation=n;w.opposite=-n;w.deviation_residual=raw-n*d;
 w.frequency_plus=c+n;w.frequency_minus=c-n;
 w.quadratic_plus=w.frequency_plus*w.frequency_plus;
 w.quadratic_minus=w.frequency_minus*w.frequency_minus;
 w.juice_difference=w.quadratic_plus-w.quadratic_minus;
 w.next_phase=(phase+8ULL*U(r))%F::TURN;
 out=w;return true;
}
struct Schedule {U voices{},lanes{},rate{},slots{},last{},work_per_second{},slot_time_n{},slot_time_d{};};
constexpr bool schedule(U voices,U lanes,U rate,Schedule& out) noexcept {
 if(voices>VOICES||!lanes||lanes>16ULL||(rate!=44100ULL&&rate!=48000ULL&&rate!=96000ULL))return false;
 const U slots=voices/lanes+U(voices%lanes!=0ULL);
 out={voices,lanes,rate,slots,slots?voices-(slots-1ULL)*lanes:0ULL,voices*rate,slots?1ULL:0ULL,rate*slots};
 return true;
}
struct Vector {W x{},y{};};
constexpr bool spatial(W h,W l,Vector& out) noexcept {
 if(h< -1000LL||h>1000LL||l< -1000LL||l>1000LL)return false;
 out={h*h-l*l,2LL*h*l};return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
