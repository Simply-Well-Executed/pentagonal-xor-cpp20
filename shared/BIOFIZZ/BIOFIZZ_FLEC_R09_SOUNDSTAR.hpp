/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R04.hpp"
#include "../SCANNINGSTAR.hpp"
// SOUNDSTAR: five typed faces, no erasure codec, no P/Q branches.
// Digital model only; the resistor is a profile witness, not an ADC or a gain law.
namespace GLONASS::BIOFIZZ::FLEC_R09::SOUNDSTAR {
namespace B=FLEC_R01;namespace C=FLEC_R04;namespace S=GLONASS::SCANNINGSTAR;
using B::L;using B::U;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
inline constexpr unsigned FACE_HZ[4]={110,220,440,880};
inline constexpr unsigned APEX_OHM=1000,RATE=48000,ALL=31;
struct PROFILE {unsigned hz[4]{110,220,440,880};unsigned resistance_ohm=APEX_OHM;};
constexpr S::STATE booleanstar(const PROFILE& p,unsigned observed) noexcept {
 if(observed>ALL)return S::STATE::FAIL;
 S::BOOLEANSTAR star{};
 for(unsigned i=0;i<4;++i)if((observed&(1u<<i))&&!star.scan(i,p.hz[i]==FACE_HZ[i]))return S::STATE::FAIL;
 if((observed&16u)&&!star.scan(4,p.resistance_ohm==APEX_OHM))return S::STATE::FAIL;
 return star.loopback0();
}
constexpr bool ready(const PROFILE& p,unsigned observed) noexcept {
 return booleanstar(p,observed)==S::STATE::PASS;
}
enum class ORDER:unsigned {ORGANIZED,RETARDED};
struct TIMING {U original{},delay{},scheduled{};ORDER order{};};
constexpr bool organize(U sample,U delay,TIMING& out) noexcept {
 if(delay>~U(0)-sample)return false;
 out={sample,delay,sample+delay,delay?ORDER::RETARDED:ORDER::ORGANIZED};return true;
}
// Synthetic already-sampled normalized amplitude: -1e6..+1e6 millionths of full scale.
// Explicit asymmetric PCM16 endpoints. No analog acquisition or physical voltage implied.
inline constexpr L FULL=1000000;
constexpr bool quantize(L amplitude,L& pcm) noexcept {
 if(amplitude<-FULL||amplitude>FULL)return false;
 const L scale=amplitude<0?32768:32767;
 L n=0;if(!C::rounded(amplitude*scale,FULL,n)||!C::pcm(n))return false;
 pcm=n;return true;
}
using COMP=C::COMP;
constexpr bool compress(const PROFILE& p,unsigned observed,L pcm,COMP& out) noexcept {
 return ready(p,observed)&&C::compand(pcm,out);
}
constexpr bool expand_base(const PROFILE& p,unsigned observed,const COMP& c,L& out) noexcept {
 if(!ready(p,observed))return false;
 // Only the code and sign are interpreted; residual is not used on this lossy branch.
 return C::expand(c.code,c.negative,out);
}
constexpr bool restore(const PROFILE& p,unsigned observed,const COMP& c,L& out) noexcept {
 return ready(p,observed)&&C::decompand(c,out);
}
struct PCM16 {unsigned char byte[2]{};};
constexpr bool write_pcm(L x,PCM16& out) noexcept {
 if(!C::pcm(x))return false;
 const U u=U(x+65536)&65535;
 out={{static_cast<unsigned char>(u&255),static_cast<unsigned char>(u>>8)}};return true;
}
constexpr L read_pcm(PCM16 p) noexcept {
 const L u=L(p.byte[0])+256*L(p.byte[1]);return u>=32768?u-65536:u;
}
constexpr bool pipi(const PROFILE& p,unsigned observed,L expected,const COMP& c,PCM16& out) noexcept {
 L r=0;PCM16 w{};
 if(!C::pcm(expected)||!restore(p,observed,c,r)||r!=expected||!write_pcm(r,w)||read_pcm(w)!=expected)return false;
 out=w;return true;
}
// D is the subwoofer. Keep layout as a relational witness, not room coordinates.
enum class POSITION:unsigned {A_REAR_LEFT,B_FRONT_RIGHT,C_CENTER_MIX,D_SUBWOOFER,F_FRONT_LEFT,G_REAR_RIGHT};
inline constexpr POSITION D_IN_FRONT_OF=POSITION::G_REAR_RIGHT;
constexpr bool fixture() noexcept {
 const PROFILE p{};COMP c{};PCM16 bytes{};TIMING t{};L x=0;
 return ready(p,ALL)&&!ready(p,15)&&quantize(500000,x)&&x==16383&&
 compress(p,ALL,-32768,c)&&pipi(p,ALL,-32768,c,bytes)&&bytes.byte[0]==0&&bytes.byte[1]==128&&
 organize(48000,110,t)&&t.scheduled==48110&&t.order==ORDER::RETARDED;
}
static_assert(sizeof(COMP)<4096&&sizeof(PCM16)==2);
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R09::SOUNDSTAR
