/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_UZUMAKI_R34.hpp"
#include "../GLONASS/GLONASS_MEMORYGON_ORIGIN.hpp"
namespace GLONASS::BIOFIZZ::ALI_R35 {
namespace Z=UZUMAKI_R34;namespace C=::SWE::BOOLEANSTAR_ABC_R33;
namespace G=::GLONASS::MEMORYGON_ORIGIN;
using C::I;using C::U;using C::Ratio;using C::Status;using C::Interval;
enum class View:unsigned {CHILD,ADULT,GRAND,CHAOSSEUM,ANTI_UZUMAKI,ALI};
struct Clock {unsigned phase{},denominator{};I advance{};};
struct Request {Clock lane[3]{};unsigned end{};};
struct Phase {Z::Role role{};unsigned numerator{},denominator{},profile_mask{},source_tick{};I advance{};};
struct BITT {U source{};unsigned center_index{};}; // reference marker, not entity
struct ALI {Request request{};Phase lane[3]{};BITT bitt{};View selected{};bool common_rate{},third_spacing{},reverse{};};
constexpr bool valid(Clock c) noexcept {
 return c.denominator&&c.denominator<=1024&&c.phase<c.denominator&&
 c.advance>=-static_cast<I>(c.denominator)&&c.advance<=static_cast<I>(c.denominator);
}
constexpr bool same_rate(Clock a,Clock b) noexcept {
 return a.advance*static_cast<I>(b.denominator)==b.advance*static_cast<I>(a.denominator);
}
constexpr unsigned phase(Clock c,unsigned tick) noexcept {
 const I d=static_cast<I>(c.denominator);
 const I n=(static_cast<I>(c.phase)+c.advance*static_cast<I>(tick))%d;
 return static_cast<unsigned>(n<0?n+d:n);
}
constexpr bool thirds(Phase a,Phase b) noexcept {
 const I d=static_cast<I>(a.denominator)*b.denominator;
 I n=static_cast<I>(b.numerator)*a.denominator-static_cast<I>(a.numerator)*b.denominator;
 if(n<0)n+=d;
 return 3*n==d;
}
constexpr Status evaluate(U source,const Request& q,unsigned step,View view,ALI& out) noexcept {
 if(!source||q.end>1000000||step>q.end||static_cast<unsigned>(view)>5)return Status::REJECTED;
 for(const auto& c:q.lane)if(!valid(c))return Status::REJECTED;
 ALI t{};t.request=q;t.bitt={source,0};t.selected=view;t.reverse=view==View::ANTI_UZUMAKI;
 const unsigned tick=t.reverse?q.end-step:step;
 Phase canonical[3]{};
 for(unsigned i=0;i<3;++i){const auto c=q.lane[i];
  canonical[i]={static_cast<Z::Role>(i),phase(c,tick),c.denominator,Z::Constants::role[i].profile_mask,tick,c.advance};
 }
 t.common_rate=same_rate(q.lane[0],q.lane[1])&&same_rate(q.lane[1],q.lane[2]);
 t.third_spacing=thirds(canonical[0],canonical[1])&&thirds(canonical[1],canonical[2])&&thirds(canonical[2],canonical[0]);
 // CHAOSSEUM is the independent-phase/rate view, not a dynamical-chaos verdict.
 for(unsigned i=0;i<3;++i)t.lane[i]=canonical[t.reverse?2-i:i];
 out=t;return Status::PASS;
}
// Six definite integrals over a bounded rational half-angle interval.
// Difference of endpoint antiderivatives; no numerical quadrature at runtime.
struct Integral {Ratio from{},to{},cosine{},sine{},tan_second{},cos_second{},sin_second{};Interval tangent{};};
constexpr bool angle(Ratio t) noexcept {
 return t.d&&t.d<=64&&t.n>-static_cast<I>(t.d)&&t.n<static_cast<I>(t.d);
}
struct Endpoint {I s{},c{},h{};};
constexpr Endpoint endpoint(Ratio t) noexcept {
 const I d=static_cast<I>(t.d),n=t.n;return {2*n*d,d*d-n*n,d*d+n*n};
}
constexpr Ratio diff(I bn,I bd,I an,I ad) noexcept {return C::reduce(bn*ad-an*bd,static_cast<U>(bd*ad));}
constexpr Status integrate(Ratio a,Ratio b,Integral& out) noexcept {
 if(!angle(a)||!angle(b))return Status::REJECTED;
 const auto x=endpoint(a),y=endpoint(b);
 Interval la{},lb{};if(C::natural_log(C::reduce(x.c,x.h),la)!=Status::PASS||
 C::natural_log(C::reduce(y.c,y.h),lb)!=Status::PASS)return Status::HOLD;
 Integral r{};r.from=a;r.to=b;r.tangent={la.lo-lb.hi,la.hi-lb.lo};
 r.cosine=diff(y.s,y.h,x.s,x.h);r.sine=diff(-y.c,y.h,-x.c,x.h);
 r.tan_second=diff(y.h*y.h,y.c*y.c,x.h*x.h,x.c*x.c);
 r.cos_second=diff(-y.s,y.h,-x.s,x.h);r.sin_second=diff(y.c,y.h,x.c,x.h);
 if(a.n*static_cast<I>(b.d)==b.n*static_cast<I>(a.d))r.tangent={0,0};
 out=r;return Status::PASS;
}
// FASTPI^SLOWPI fixed R33 rational seeds. Enclosure, not a new constant of nature.
// exp(z/8) via 16 positive Taylor terms plus outward tail, then square three times.
struct Power {Interval value{};bool valid{};};
consteval Power fixed_power() {
 Interval l{};if(C::natural_log(C::pi_seed[0],l)!=Status::PASS||l.lo<0)return {};
 constexpr I q=1000000,den=113*8000;
 const I lo=l.lo*355/den,hi=C::ceildiv(l.hi*355,den);
 if(lo<0||hi>q/2)return {};
 I a=q,b=q,tl=q,th=q;
 for(I k=1;k<=16;++k){tl=tl*lo/(q*k);th=C::ceildiv(th*hi,q*k);a+=tl;b+=th;}
 b+=2*C::ceildiv(th*hi,17*q);
 for(unsigned k=0;k<3;++k){if(a>10000000||b>10000000)return {};
  a=a*a/q;b=C::ceildiv(b*b,q);}
 return {{a,b},true};
}
struct Static {
 inline static constexpr Power power=fixed_power();
 inline static constexpr U stride=G::PAGE,span=64*stride;
};
static_assert(Static::power.valid&&Static::power.value.lo<=37839853&&Static::power.value.hi>=37839854);
static_assert(Static::span==262144);
// Nine typed fields, local BIOFIZZ successor view; no historical Vec9a ABI alias.
// OEP is a caller-selected logical origin, not executable address or live pointer.
struct Arena {U source{},arena{},generation{},oep{};};
struct Vec91 {U source{},arena{},generation{},oep{};unsigned local{},x{},y{},z{};U offset{};};
struct Location {Vec91 vec{};U address{};G::TUCKEDINJEWEL coordinate{};bool retired{};};
constexpr bool valid(Arena a) noexcept {
 return a.source&&a.arena&&a.generation&&a.oep%Static::stride==0&&a.oep<=G::BANK-Static::span;
}
constexpr bool locate(Arena a,C::Identity id,Location& out) noexcept {
 if(!valid(a)||!C::valid(id)||id.source!=a.source)return false;
 const unsigned k=id.local-1;C::Address c{};
 if(!C::decode(k,c))return false;
 const U offset=static_cast<U>(k)*Static::stride,addr=a.oep+offset;
 Location r{};r.vec={a.source,a.arena,a.generation,a.oep,id.local,c.x,c.y,c.z,offset};
 r.address=addr;r.retired=id.retired;U back{};
 if(!G::GLITZYTING(addr,1,r.coordinate)||!G::ZIPPER(r.coordinate,1,back)||back!=addr)return false;
 out=r;return true;
}
constexpr bool recover(Arena a,U address,C::Identity& out) noexcept {
 if(!valid(a)||address<a.oep||address-a.oep>=Static::span||(address-a.oep)%Static::stride)return false;
 const unsigned local=static_cast<unsigned>((address-a.oep)/Static::stride)+1;
 out={a.source,local,local==64};return true;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
