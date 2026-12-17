// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_TORNRADAM.hpp"
#include "GLONASS_RASTER23D_CPU_SHADER.hpp"
namespace GLONASS::CONCERTO::GRAPHICS {
namespace A=TORNRADAM;
namespace H=A::H;
namespace RASTER=::GLONASS::VERTEX23D::RASTER23D;
using STATUS=A::STATUS;
using Q=R::RATIONAL<8>;
inline constexpr U MUE=1000000,EXPERIMENTAL_FPS=112;
// MUE is the micro scale (10^-6), not a universal unit or musical tempo.
// SOUP is a declarative phase model, independent of browser/CSS runtime.
struct SOUP {U source{},protocol{},duration_mue{},fps_n{},fps_d{};};
struct PHASE {Q elapsed{},linear{},oif{},complement{};bool reverse{};};
constexpr STATUS phase(const SOUP& s,U frame,PHASE& out) noexcept {
 if(!s.source||!s.protocol||!s.duration_mue||!s.fps_n||!s.fps_d)return STATUS::REJECTED;
 Q f{},rate{},duration{},cycles{},one{},two{},three{},x2{},x3{},a{},b{};
 PHASE p{};
 if(R::make(false,frame,1,f)!=R::STATE::EXACT||
 R::make(false,s.fps_n,s.fps_d,rate)!=R::STATE::EXACT||
 R::make(false,s.duration_mue,MUE,duration)!=R::STATE::EXACT||
 R::quotient(f,rate,p.elapsed)!=R::STATE::EXACT||
 R::quotient(p.elapsed,duration,cycles)!=R::STATE::EXACT)return STATUS::HOLD;
 R::NAT<8> cycle{},rem{};
 if(!R::divmod(cycles.numerator,cycles.denominator,cycle,rem))return STATUS::HOLD;
 p.reverse=(cycle.limb[0]&1)!=0;p.linear.numerator=rem;p.linear.denominator=cycles.denominator;
 if(R::normalize(p.linear)!=R::STATE::EXACT||R::make(false,1,1,one)!=R::STATE::EXACT||
 R::make(false,2,1,two)!=R::STATE::EXACT||R::make(false,3,1,three)!=R::STATE::EXACT)return STATUS::HOLD;
 if(p.reverse&&R::difference(one,p.linear,p.linear)!=R::STATE::EXACT)return STATUS::HOLD;
 // OIF: experimental exact smoothstep 3x^2-2x^3, not CSS cubic-bezier.
 if(R::product(p.linear,p.linear,x2)!=R::STATE::EXACT||
 R::product(x2,p.linear,x3)!=R::STATE::EXACT||
 R::product(three,x2,a)!=R::STATE::EXACT||R::product(two,x3,b)!=R::STATE::EXACT||
 R::difference(a,b,p.oif)!=R::STATE::EXACT||
 R::difference(one,p.oif,p.complement)!=R::STATE::EXACT)return STATUS::HOLD;
 out=p;return STATUS::EXACT;
}
// NTZ is provenance classification, not physical optical measurement.
enum class FACE:U { I=1,P=2,B=3,D=4,Q=5 };
enum class NTZ:U { NATIVE=1,PREDICTED=2,REPEATED=3 };
struct FRAME {U stream{},protocol{},ordinal{},source{},revision{},route{};FACE face{};NTZ zone{};H::Digest pixels{};};
constexpr bool project(const FRAME& f,A::ROW& out) noexcept {
 if(!f.stream||!f.protocol||f.ordinal==~U(0)||!f.source||!f.revision||!f.route||
 U(f.face)<1||U(f.face)>4||U(f.zone)<1||U(f.zone)>3)return false;
 if((f.face==FACE::D||f.face==FACE::I)&&f.zone!=NTZ::NATIVE)return false;
 if((f.face==FACE::P||f.face==FACE::B)&&f.zone==NTZ::NATIVE)return false;
 bool present=false;for(auto b:f.pixels.bytes)present|=b!=0;if(!present)return false;
 H::Stream h;A::W::Byte bytes[8]{};
 const U fields[]={0x4354534f55500001ULL,U(f.face),U(f.zone)};
 for(U x:fields){A::W::B::put(bytes,x);if(!h.update(bytes,8))return false;}
 H::Digest seal{};if(!h.update(f.pixels.bytes,32)||!h.finish(seal))return false;
 out={{A::DOMAIN::GRAPHICS,f.protocol,f.stream,f.ordinal+1},f.source,f.revision,f.route,seal};return true;
}
// Hash semantic RASTER23D pixel fields, never compiler padding.
constexpr bool raster_digest(const RASTER::FRAMEBUFFER& frame,H::Digest& out) noexcept {
 H::Stream h;A::W::Byte bytes[8]{};
 const U header[]={0x4354524153540001ULL,RASTER::WIDTH,RASTER::HEIGHT};
 for(U x:header){A::W::B::put(bytes,x);if(!h.update(bytes,8))return false;}
 for(unsigned y=0;y<RASTER::HEIGHT;++y)for(unsigned x=0;x<RASTER::WIDTH;++x){
  const auto& p=frame.pixels[y][x];
  if(!RASTER::VALID(p.color))return false;
  const U fields[]={p.color.r,p.color.g,p.color.b,U(p.depth),p.face,p.triangle,U(p.covered)};
  for(U v:fields){A::W::B::put(bytes,v);if(!h.update(bytes,8))return false;}
 }
 return h.finish(out);
}
struct REPORT {A::REPORT ranking{};U native{},predicted{},repeated{};bool present=false;};
template<unsigned C>constexpr STATUS reconcile(const FRAME(&frames)[C],U count,const H::Digest* anchor,REPORT& out) noexcept {
 static_assert(C>=1&&C<=4096);
 if(count>C)return STATUS::REJECTED;if(!count)return STATUS::HOLD;
 A::ROW rows[C]{};A::RANK ranks[C]{};REPORT r{};
 for(U i=0;i<count;++i)if(!project(frames[i],rows[i]))return STATUS::REJECTED;
 const auto s=A::reduxtun(rows,count,anchor,ranks,r.ranking);if(s!=STATUS::EXACT)return s;
 // Conflict report is explicitly published; no qualified frame counts.
 if(r.ranking.review){out=r;return STATUS::HOLD;}
 for(U i=0;i<count;++i)if(A::radam(ranks[i].state)){
  switch(frames[i].zone){case NTZ::NATIVE:++r.native;break;case NTZ::PREDICTED:++r.predicted;break;case NTZ::REPEATED:++r.repeated;break;}
 }
 r.present=true;out=r;return STATUS::EXACT;
}
inline constexpr bool OPTICAL_MEASURED=false,ENERGY_MEASURED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
