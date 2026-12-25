/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_ORGANISMS_R01.hpp"
// Offline educational models only. No physical network, device, clinical use,
// or change to historical STOP Z-CLINE, CROWN, UZUMAKI or DISTORT contracts.
namespace GLONASS::BIOFIZZ::DISTORTION_R01 {
namespace O=ORGANISMS_R01;
namespace W=O::W;
namespace B=O::T::B;
using W::U32;using W::U64;using W::U128;using O::A_SEED;
using L=long long;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,NETWORK=false;
constexpr U32 reverse(U32 x) noexcept {
 U32 y=0;
 for(unsigned i=0;i<32;++i)y=(y<<1)|((x>>i)&1u);
 return y;
}
constexpr U32 mask(unsigned prefix) noexcept {
 return prefix==0?0u:prefix>=32?~0u:~0u<<(32-prefix);
}
struct Z_CLINE {unsigned prefix{};U32 network_id{},host_id{};};
struct VIEW {U32 address{},mask_bits{},network{},host{};};
struct UZUMAKI {A_SEED A{};VIEW CROCODILE{},ALIGATOR{};Z_CLINE seam{};U32 last{};U64 addresses{};};
constexpr bool same(VIEW a,VIEW b) noexcept {
 return a.address==b.address&&a.mask_bits==b.mask_bits&&a.network==b.network&&a.host==b.host;
}
constexpr bool same(const UZUMAKI& a,const UZUMAKI& b) noexcept {
 return O::T::P::same(a.A,b.A)&&same(a.CROCODILE,b.CROCODILE)&&same(a.ALIGATOR,b.ALIGATOR)&&
 a.seam.prefix==b.seam.prefix&&a.seam.network_id==b.seam.network_id&&a.seam.host_id==b.seam.host_id&&
 a.last==b.last&&a.addresses==b.addresses;
}
// Z_CLINE is a typed prefix boundary here, not the program incident ledger.
// ALIGATOR is a whole-word reversed view, not an ordinary routable address.
constexpr bool join(B::MODE m,A_SEED a,U32 address,unsigned prefix,UZUMAKI& out) noexcept {
 if(!O::valid(a)||prefix>32||unsigned(m)>1)return false;
 const U32 bits=mask(prefix),rtl=reverse(address),rb=reverse(bits);
 U32 n=0,h=0;
 if(m==B::MODE::VAMPIRE){n=address&bits;h=address&~bits;}
 else for(unsigned i=0;i<32;++i){
  const U32 bit=1u<<i;
  if(address&bit){if(i>=32-prefix)n|=bit;else h|=bit;}
 }
 const VIEW c{address,bits,n,h},al{rtl,rb,rtl&rb,rtl&~rb};
 if(reverse(al.network)!=n||reverse(al.host)!=h||(n|h)!=address||(n&h))return false;
 const UZUMAKI t{a,c,al,{prefix,n,h},n|~bits,U64(1)<<(32-prefix)};
 out=t;return true;
}
constexpr bool reconstruct(A_SEED a,const UZUMAKI& observed,U32& out) noexcept {
 if(!O::T::P::same(a,observed.A)||observed.seam.prefix>32)return false;
 UZUMAKI g{},v{};const U32 q=observed.seam.network_id|observed.seam.host_id;
 if(!join(B::MODE::GOLDEN,a,q,observed.seam.prefix,g)||
    !join(B::MODE::VAMPIRE,a,q,observed.seam.prefix,v)||!same(g,v)||!same(g,observed))return false;
 out=q;return true;
}
constexpr bool pipi(A_SEED a,U32 original,unsigned prefix,const UZUMAKI& observed) noexcept {
 U32 q=0;return reconstruct(a,observed,q)&&q==original&&prefix==observed.seam.prefix;
}
// Explicit /31 policy: no directed broadcast on point-to-point; /32 host route.
enum class LINK:unsigned {ORDINARY,POINT_TO_POINT};
struct HOSTS {U64 usable{};bool directed_broadcast{};};
constexpr bool hosts(unsigned p,LINK kind,HOSTS& out) noexcept {
 if(p>32||unsigned(kind)>1||(p==31&&kind!=LINK::POINT_TO_POINT))return false;
 out=p==32?HOSTS{1,false}:p==31?HOSTS{2,false}:HOSTS{(U64(1)<<(32-p))-2,true};
 return true;
}
// 24 fractional decimal positions, eight base-1000 groups; same U128
// numerator with implied scale 10^24, not multiplication by 10^24.
struct DECIMAL24 {U128 whole{};U32 fraction[8]{};};
constexpr U32 div1000(U128 a,U128& q) noexcept {
 U64 rem=0;U128 t{};
 for(unsigned i=4;i>0;--i){const U64 n=(rem<<32)|a.limb[i-1];t.limb[i-1]=U32(n/1000);rem=n%1000;}
 q=t;return U32(rem);
}
constexpr DECIMAL24 decimal24(U128 numerator) noexcept {
 DECIMAL24 d{};
 for(unsigned i=8;i>0;--i)d.fraction[i-1]=div1000(numerator,numerator);
 d.whole=numerator;return d;
}
constexpr bool decimal_join(const DECIMAL24& d,U128& out) noexcept {
 U128 n=d.whole;
 for(unsigned i=0;i<8;++i){
  if(d.fraction[i]>999||!W::multiply_small(n,1000,n)||!O::add(n,W::from(d.fraction[i]),n))return false;
 }
 out=n;return true;
}
// ARCARC: proposed exact coordinate fallback for cardinal/diagonal directions.
// Other rays need a qualified numerical inverse solver; zero vector is undefined.
// Winding is separately supplied, never inferred from a static ray.
constexpr bool arcarc(L x,L y,L turns,L& degrees) noexcept {
 if(x<-1000000||x>1000000||y<-1000000||y>1000000||turns<-3||turns>3||(!x&&!y))return false;
 L a=0;
 if(!y)a=x>0?0:180;
 else if(!x)a=y>0?90:270;
 else if(x==y)a=x>0?45:225;
 else if(x==-y)a=x>0?315:135;
 else return false;
 degrees=a+360*turns;return true;
}
// Ideal long-channel enhancement NMOS, lambda=0, fixed threshold.
// Voltages in mV; beta=mu_n*Cox*(W/L) in integer uA/V^2.
// Current numerator / 2,000,000 = uA; conductance numerators /1000 = uA/V.
// Small-signal R_on at Vds=0: 10^9/(beta*overdrive_mV) ohms.
// No subthreshold, body effect, breakdown, dynamics, heating or device rating.
enum class REGION:unsigned {CUTOFF,TRIODE,SATURATION};
struct MOS_INPUT {A_SEED A{};L vgs{},vth{},vds{},process{},aspect{};};
struct MOS {REGION region{};L beta{},overdrive{},channel{},excess{},current{},linear{},
 curvature_loss{},gm{},gds{},ron_num{},ron_den{};bool ron_finite{};};
inline constexpr L CURRENT_DEN=2000000,CONDUCTANCE_DEN=1000;
constexpr bool valid(MOS_INPUT a) noexcept {
 return O::valid(a.A)&&a.vgs>=0&&a.vgs<=5000&&a.vth>=0&&a.vth<=5000&&
 a.vds>=0&&a.vds<=5000&&a.process>=1&&a.process<=1000&&a.aspect>=1&&a.aspect<=100;
}
constexpr bool same(MOS a,MOS b) noexcept {
 return a.region==b.region&&a.beta==b.beta&&a.overdrive==b.overdrive&&a.channel==b.channel&&
 a.excess==b.excess&&a.current==b.current&&a.linear==b.linear&&a.curvature_loss==b.curvature_loss&&
 a.gm==b.gm&&a.gds==b.gds&&a.ron_num==b.ron_num&&a.ron_den==b.ron_den&&a.ron_finite==b.ron_finite;
}
constexpr bool mos(B::MODE m,MOS_INPUT a,MOS& out) noexcept {
 if(!valid(a)||unsigned(m)>1)return false;
 MOS t{};t.beta=a.process*a.aspect;t.overdrive=a.vgs-a.vth;
 if(t.overdrive<=0){t.region=REGION::CUTOFF;t.excess=a.vds;out=t;return true;}
 const L v=t.overdrive,d=a.vds<v?a.vds:v,b=t.beta;
 t.region=a.vds<v?REGION::TRIODE:REGION::SATURATION;
 t.channel=d;t.excess=a.vds-d;
 t.linear=2*b*v*d;t.curvature_loss=b*d*d;
 // GOLDEN completed square, VAMPIRE linear-minus-quadratic.
 t.current=m==B::MODE::GOLDEN?b*(v*v-(v-d)*(v-d)):t.linear-t.curvature_loss;
 if(t.current!=t.linear-t.curvature_loss)return false;
 t.gm=b*d;t.gds=b*(v-d);t.ron_num=1000000000;t.ron_den=b*v;t.ron_finite=true;
 out=t;return true;
}
// Recover drain input from channel + retained excess, then check the entire
// record. Saturation current alone cannot determine Vds. Other inputs are
// independently supplied; this is not a general MOS parameter estimator.
constexpr bool mos_pipi(MOS_INPUT expected,MOS observed) noexcept {
 if(!valid(expected)||observed.channel<0||observed.channel>5000||
    observed.excess<0||observed.excess>5000||observed.channel+observed.excess!=expected.vds)return false;
 MOS g{},v{};return mos(B::MODE::GOLDEN,expected,g)&&mos(B::MODE::VAMPIRE,expected,v)&&same(g,v)&&same(g,observed);
}
constexpr bool fixture() noexcept {
 constexpr A_SEED a{1,2,3,4,5};UZUMAKI u{};U32 q=0;
 if(!join(B::MODE::GOLDEN,a,0xc8c8c850u,27,u)||u.seam.network_id!=0xc8c8c840u||
    u.seam.host_id!=16||u.last!=0xc8c8c85fu||u.addresses!=32||
    !pipi(a,0xc8c8c850u,27,u)||!reconstruct(a,u,q)||q!=0xc8c8c850u)return false;
 auto bad=u;bad.ALIGATOR.host^=1;
 if(reconstruct(a,bad,q)||q!=0xc8c8c850u)return false;
 U128 n=W::from(1),restored{};
 for(unsigned i=0;i<24;++i)if(!W::multiply_small(n,10,n))return false;
 const auto d=decimal24(n);
 if(!W::same(d.whole,W::from(1))||!decimal_join(d,restored)||!W::same(n,restored))return false;
 L theta=0;if(!arcarc(0,-1,1,theta)||theta!=630||arcarc(0,0,0,theta)||theta!=630)return false;
 MOS_INPUT in{a,1000,300,100,50,10};MOS t{};
 if(!mos(B::MODE::GOLDEN,in,t)||t.current!=65000000||t.linear!=70000000||
    t.curvature_loss!=5000000||t.ron_den!=350000||!mos_pipi(in,t))return false;
 in.vds=900;
 if(!mos(B::MODE::VAMPIRE,in,t)||t.current!=245000000||t.excess!=200||
    t.gds!=0||!mos_pipi(in,t))return false;
 return true;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::DISTORTION_R01
