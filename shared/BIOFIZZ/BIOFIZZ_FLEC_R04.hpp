/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R03.hpp"
// Frozen R01-R03 preserved. Synthetic four-sample conditioning, not hardware.
namespace GLONASS::BIOFIZZ::FLEC_R04 {
namespace B=FLEC_R01;
namespace T=FLEC_R03;
using B::L;using B::U;using B::MODE;using B::CUSTODY;using B::FRAME;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,CRE_QUALIFIED=false;
inline constexpr U PS=1000000000000ULL,TAU_MAX=500000000ULL;
inline constexpr unsigned N=4,HEADER=88,STRIDE=28,PHASE=HEADER+N*STRIDE,SIZE=PHASE+N*16;
static_assert((TAU_MAX*FLEC_R02::MAX_RATE+PS)*65536ULL < (U(1)<<63));
enum class MIX:unsigned {DIRECT,PREVIOUS_AVERAGE};
struct PROFILE {CUSTODY A{};U first_sample{};T::RC rc{};unsigned rate{};L initial{};MIX mix{};};
struct COEFF {L a{},b{},d{};};
constexpr bool pcm(L x) noexcept {return x>=-32768&&x<=32767;}
constexpr bool coeff(PROFILE p,COEFF& out) noexcept {
 U tau=0;
 if(!B::valid(p.A)||p.first_sample>~U(0)-N||!T::tau_ps(p.rc,tau)||tau>TAU_MAX||
    !p.rate||p.rate>FLEC_R02::MAX_RATE||!pcm(p.initial)||unsigned(p.mix)>1)return false;
 const L a=L(tau*p.rate),b=L(PS);out={a,b,a+b};return true;
}
// Analog cutoff bounds in Hz, not the discrete filter's response.
struct RATIO {U n{},d{};};
struct INTERVAL {RATIO lo{},hi{};};
constexpr bool cutoff(PROFILE p,INTERVAL& out) noexcept {
 COEFF c{};U tau=0;
 if(!coeff(p,c)||!T::tau_ps(p.rc,tau))return false;
 out={{PS*1000000ULL,2*tau*3141593ULL},{PS*1000000ULL,2*tau*3141592ULL}};return true;
}
constexpr U mag(L x) noexcept {return x<0?U(-(x+1))+1:U(x);}
constexpr bool rounded(L n,L d,L& q) noexcept {
 T::TIME t{};if(d<=0||!T::quantize(mag(n),U(d),0,t)||t.sample>(U(1)<<63)-1)return false;
 q=n<0?-L(t.sample):L(t.sample);return true;
}
// Backward Euler on integer PCM counts, with signed exact numerator residual.
struct STEP {L y{},residual{};};
constexpr bool filter(MODE m,COEFF c,L prev,L x,STEP& out) noexcept {
 if(unsigned(m)>1||!pcm(prev)||!pcm(x)||c.a<1||c.a>L(TAU_MAX*FLEC_R02::MAX_RATE)||
    c.b!=L(PS)||c.d!=c.a+c.b)return false;
 const L n=m==MODE::GOLDEN?c.a*prev+c.b*x:c.d*prev+c.b*(x-prev);
 L y=0;if(!rounded(n,c.d,y)||!pcm(y))return false;
 out={y,n-c.d*y};return true;
}
constexpr bool inverse_filter(COEFF c,L prev,STEP s,L& out) noexcept {
 if(!pcm(prev)||!pcm(s.y)||c.a<1||c.a>L(TAU_MAX*FLEC_R02::MAX_RATE)||
    c.b!=L(PS)||c.d!=c.a+c.b||mag(s.residual)>U(c.d/2))return false;
 const L n=c.d*s.y+s.residual-c.a*prev;
 if(n%c.b||!pcm(n/c.b))return false;
 const L x=n/c.b;STEP verify{};
 if(!filter(MODE::VAMPIRE,c,prev,x,verify)||verify.y!=s.y||verify.residual!=s.residual)return false;
 out=x;return true;
}
// LISP is a synthetic delayed-mix proxy, not a speech or vocal-tract model.
constexpr bool articulate(MIX m,L prev,L y,STEP& out) noexcept {
 if(!pcm(prev)||!pcm(y)||unsigned(m)>1)return false;
 if(m==MIX::DIRECT){out={y,0};return true;}
 L z=0;const L n=prev+y;if(!rounded(n,2,z))return false;
 out={z,n-2*z};return true;
}
constexpr bool inverse_mix(MIX m,L prev,STEP s,L& out) noexcept {
 if(!pcm(prev)||!pcm(s.y)||unsigned(m)>1||mag(s.residual)>1)return false;
 const L y=m==MIX::DIRECT?s.y:2*s.y+s.residual-prev;
 STEP check{};if(!articulate(m,prev,y,check)||check.y!=s.y||check.residual!=s.residual)return false;
 out=y;return true;
}
// Custom three-segment magnitude quantizer (not G.711).
// Sign and CROCODILE/ALIGATOR remainder are required for exact restoration.
struct COMP {unsigned code{};bool negative{};B::OFFSET remainder{};};
constexpr bool expand(unsigned code,bool neg,L& out) noexcept {
 if(code>720||(!code&&neg))return false;
 const L a=code<256?L(code):code<496?256+16*L(code-256):4096+128*L(code-496);
 const L x=neg?-a:a;if(!pcm(x))return false;
 out=x;return true;
}
constexpr bool compand(L x,COMP& out) noexcept {
 if(!pcm(x))return false;
 const U a=mag(x);const unsigned k=unsigned(a<256?a:a<4096?256+(a-256)/16:496+(a-4096)/128);
 L base=0;B::OFFSET r{};
 if(!expand(k,x<0,base)||!B::offset(x-base,r))return false;
 out={k,x<0,r};return true;
}
constexpr bool decompand(COMP c,L& out) noexcept {
 L base=0,r=0;
 if(!expand(c.code,c.negative,base)||!B::recover(c.remainder,r)||mag(r)>127||!pcm(base+r))return false;
 COMP check{};if(!compand(base+r,check)||check.code!=c.code||check.negative!=c.negative||
 check.remainder.crocodile!=c.remainder.crocodile||check.remainder.aligator!=c.remainder.aligator)return false;
 out=base+r;return true;
}
struct PACKET {unsigned char bytes[SIZE]{};};
constexpr bool put(PACKET& p,unsigned i,unsigned width,U x) noexcept {
 if(!width||width>8||i>SIZE-width||(width<8&&(x>>(8*width))))return false;
 for(unsigned j=0;j<width;++j){p.bytes[i+j]=static_cast<unsigned char>(x&255u);x>>=8;}return true;
}
constexpr U get(const PACKET& p,unsigned i,unsigned width) noexcept {
 if(!width||width>8||i>SIZE-width)return 0;
 U x=0;for(unsigned j=0;j<width;++j)x|=U(p.bytes[i+j])<<(8*j);return x;
}
inline constexpr U SIGN=U(1)<<63;
constexpr bool put_signed(PACKET& p,unsigned i,L x) noexcept {
 const U a=mag(x);return a<SIGN&&put(p,i,8,a|(x<0?SIGN:0));
}
constexpr bool get_signed(const PACKET& p,unsigned i,U limit,L& out) noexcept {
 if(i>SIZE-8||limit>=SIGN)return false;
 const U u=get(p,i,8),a=u&(SIGN-1);
 if(a>limit||(!a&&(u&SIGN)))return false;
 out=(u&SIGN)?-L(a):L(a);return true;
}
constexpr bool same(const PACKET& a,const PACKET& b) noexcept {
 for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
constexpr bool header(PROFILE p,PACKET& out) noexcept {
 COEFF c{};if(!coeff(p,c))return false;
 PACKET w{};
 if(!put(w,0,4,0x34434c46)||!put(w,4,1,1)||!put(w,5,1,unsigned(p.mix))||!put(w,6,1,N)||
 !put(w,8,8,p.A.source)||!put(w,16,8,p.A.session)||!put(w,24,8,p.A.generation)||
 !put(w,32,8,p.A.route)||!put(w,40,8,p.A.protocol)||!put(w,48,8,p.first_sample)||
 !put(w,56,4,p.rate)||!put(w,60,8,p.rc.resistance_ohm)||!put(w,68,8,p.rc.capacitance_pF)||
 !put_signed(w,76,p.initial))return false;
 out=w;return true;
}
// Fixed packet binds source profile, stage residuals and post-mix I/Q.
// It is a local witness format, NOT a WAV or MIDI bitstream.
constexpr bool encode(MODE m,PROFILE p,const FRAME& x,PACKET& out) noexcept {
 COEFF c{};PACKET w{};
 if(!coeff(p,c)||!header(p,w)||!B::valid(x)||unsigned(m)>1)return false;
 L prev=p.initial;FRAME z{};
 for(unsigned j=0;j<N;++j){
  STEP y{},mix{};COMP comp{};L r=0;
  if(!filter(m,c,prev,x.x[j],y)||!articulate(p.mix,prev,y.y,mix)||
     !compand(mix.y,comp)||!B::recover(comp.remainder,r))return false;
  const unsigned i=HEADER+j*STRIDE;
  if(!put(w,i,2,comp.code)||!put(w,i+2,1,comp.negative?1u:0u)||
     !put_signed(w,i+4,r)||!put_signed(w,i+12,mix.residual)||!put_signed(w,i+20,y.residual))return false;
  z.x[j]=mix.y;prev=y.y;
 }
 B::SPECTRUM s{};if(!B::spectrum(m,z,s))return false;
 for(unsigned k=0;k<N;++k)if(!put_signed(w,PHASE+16*k,s.bin[k].re)||!put_signed(w,PHASE+16*k+8,s.bin[k].im))return false;
 out=w;return true;
}
constexpr bool restore(PROFILE p,const PACKET& w,FRAME& out) noexcept {
 COEFF c{};PACKET h{};
 if(!coeff(p,c)||!header(p,h))return false;
 for(unsigned i=0;i<HEADER;++i)if(w.bytes[i]!=h.bytes[i])return false;
 FRAME x{},z{};L prev=p.initial;
 for(unsigned j=0;j<N;++j){
  const unsigned i=HEADER+j*STRIDE;
  const U code=get(w,i,2),neg=get(w,i+2,1);
  L r=0,mix=0,rc=0,y=0;B::OFFSET witness{};
  if(code>720||neg>1||w.bytes[i+3]||!get_signed(w,i+4,127,r)||!B::offset(r,witness)||
     !get_signed(w,i+12,1,mix)||!get_signed(w,i+20,U(c.d/2),rc)||
     !decompand({unsigned(code),neg!=0,witness},z.x[j])||
     !inverse_mix(p.mix,prev,{z.x[j],mix},y)||!inverse_filter(c,prev,{y,rc},x.x[j]))return false;
  prev=y;
 }
 B::SPECTRUM s{};FRAME observed{};
 for(unsigned k=0;k<N;++k)if(!get_signed(w,PHASE+16*k,131072,s.bin[k].re)||
 !get_signed(w,PHASE+16*k+8,131072,s.bin[k].im))return false;
 if(!B::inverse(s,observed))return false;
 for(unsigned j=0;j<N;++j)if(observed.x[j]!=z.x[j])return false;
 PACKET g{},v{};
 if(!encode(MODE::GOLDEN,p,x,g)||!encode(MODE::VAMPIRE,p,x,v)||!same(g,v)||!same(g,w))return false;
 out=x;return true;
}
constexpr bool pipi(PROFILE p,const FRAME& expected,const PACKET& observed) noexcept {
 FRAME recovered{};if(!B::valid(expected)||!restore(p,observed,recovered))return false;
 for(unsigned j=0;j<N;++j)if(recovered.x[j]!=expected.x[j])return false;
 return true;
}
constexpr bool fixture() noexcept {
 const PROFILE p{{1,2,3,4,5},17,{250000,1000},4000,0,MIX::PREVIOUS_AVERAGE};
 const FRAME x{{1000,-1000,32767,-32768}};
 PACKET w{};FRAME r{};L n=0;
 return encode(MODE::GOLDEN,p,x,w)&&pipi(p,x,w)&&restore(p,w,r)&&r.x[3]==-32768&&
 get(w,HEADER+2*STRIDE,2)==526&&get_signed(w,HEADER+2*STRIDE+4,127,n)&&n==69&&
 get_signed(w,PHASE+16,131072,n)&&n==-7755&&get_signed(w,PHASE+24,131072,n)&&n==3877;
}
static_assert(fixture());
static_assert(SIZE==264&&sizeof(PACKET)==SIZE);
} // GLONASS::BIOFIZZ::FLEC_R04
