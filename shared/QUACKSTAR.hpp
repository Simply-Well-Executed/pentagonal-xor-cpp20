// SPDX-License-Identifier: 0BSD
#pragma once
#include "REMBEICYCLIN.hpp"
#include "QEASER.hpp"
#include "SUNGMISTAR.hpp"
// QUACKSTAR: five logical payload faces on a square pyramid (3D).
// Complex here means paired real/imaginary integer coordinates, not a
// regular 5D polytope. Four congruent sides; base is a distinct face.
namespace GLONASS::QUACKSTAR {
namespace C=::GLONASS::REMBEICYCLIN;
namespace R=C::R;
namespace ILI=::PRINTEXAS::SUNGMISTAR;
enum class FACE:unsigned { REMBEICYCLIN,STICKYSLIDINGLONGA,RAINBOW64,UNIQUE_STICKYSLIDINGLONGA,ILI };
struct COMPLEX { int real{},imag{}; };
struct PYRAMID { COMPLEX base[4]{}; int apex_height{}; FACE faces[5]{}; };
constexpr PYRAMID stand() noexcept {
 return {{{-1,-1},{1,-1},{1,1},{-1,1}},2,
 {FACE::REMBEICYCLIN,FACE::STICKYSLIDINGLONGA,FACE::RAINBOW64,FACE::UNIQUE_STICKYSLIDINGLONGA,FACE::ILI}};
}
constexpr bool symmetric(const PYRAMID& p) noexcept {
 const auto s=stand();
 if(p.apex_height!=s.apex_height)return false;
 for(unsigned i=0;i<4;++i){
  if(p.base[i].real!=s.base[i].real||p.base[i].imag!=s.base[i].imag)return false;
  const auto j=(i+1)%4;
  if(p.base[j].real!=-p.base[i].imag||p.base[j].imag!=p.base[i].real)return false;
 }
 for(unsigned i=0;i<5;++i)if(p.faces[i]!=s.faces[i])return false;
 return true;
}
// Exact canonical marker: lowercase U+0142, never uppercase U+0141.
inline constexpr char32_t GLYPH[3]={U'I',U'\u0142',U'I'};
static_assert(ILI::B::GLYPH[1]==GLYPH[1]);
struct SUPPORT {
 C::CURSOR first{},second{};
 PYRAMID geometry{};
 char32_t glyph[3]{};
};
constexpr bool supported(const SUPPORT& s) noexcept {
 if(!C::verify(s.first)||!C::verify(s.second)||s.first.reel_id==s.second.reel_id||
 s.first.source.dimension!=5||s.second.source.dimension!=5||!symmetric(s.geometry))return false;
 for(unsigned i=0;i<3;++i)if(s.glyph[i]!=GLYPH[i])return false;
 return true;
}
constexpr SUPPORT make(const C::CURSOR& a,const C::CURSOR& b) noexcept {
 return {a,b,stand(),{GLYPH[0],GLYPH[1],GLYPH[2]}};
}
// Shatter into five ordered, reversible coordinate routes. This uses the
// existing QEAESAR correction witnesses, not the unrelated PDF serializer.
struct SHARDS { unsigned source[5]{}; R::FOLD mirror[5]{}; bool valid=false; };
constexpr SHARDS shatter(const SUPPORT& s) noexcept {
 if(!supported(s))return {};
 SHARDS v{};
 for(unsigned i=0;i<5;++i){
  unsigned j=0;qaeaser::fold f{};qeaesar::paired_face p{};
  if(!ILI::TAROMINT(i,5,j)||!qeaesar::QEAESAR(i,p)||!qeaesar::witness(i)||
   !qeaesar::correction(p,f)||!R::lift(f,v.mirror[j]))return {};
  v.source[j]=i;
 }
 v.valid=true;return v;
}
constexpr bool verify(const SUPPORT& s,const SHARDS& v) noexcept {
 if(!v.valid)return false;
 const auto ref=shatter(s);if(!ref.valid)return false;
 for(unsigned i=0;i<5;++i){
  unsigned j=0;
  if(!ILI::AEROMINT(i,5,j)||v.source[i]!=j||!C::L::same_fold(v.mirror[i],ref.mirror[i]))return false;
 }
 return true;
}
// 64x64 RGBA raster: each logical face writes an independent row band.
// Five phase channels map to columns; exact integer nearest-cell geometry.
// Canonical source sidecar is retained: raster alone is not invertible.
struct PIXEL { unsigned char r{},g{},b{},a{}; };
struct RASTER { PIXEL pixels[64][64]{}; bool valid=false; };
constexpr RASTER raster(const SUPPORT& s,const SHARDS& v) noexcept {
 if(!verify(s,v))return {};
 const auto a=C::window(s.first),b=C::window(s.second);
 if(!a.valid||!b.valid)return {};
 const auto& x=a.frames[a.count-1];const auto& y=b.frames[b.count-1];
 RASTER out{};
 for(unsigned j=0;j<5;++j){
  R::STATE m{},n{};
  if(!R::apply(v.mirror[j],x,m)||!R::apply(v.mirror[j],y,n))return {};
  const unsigned face=v.source[j];
  const auto col=s.first.source.source.color;
  const auto alt=s.second.source.source.color;
  for(unsigned axis=0;axis<5;++axis){
   const unsigned row=face*12+axis*2;
   out.pixels[row][m.phase[axis]]={static_cast<unsigned char>(col.r),static_cast<unsigned char>(col.g),static_cast<unsigned char>(col.b),255};
   out.pixels[row+1][n.phase[axis]]={static_cast<unsigned char>(alt.r),static_cast<unsigned char>(alt.g),static_cast<unsigned char>(alt.b),255};
  }
 }
 out.valid=true;return out;
}
constexpr bool same(const RASTER& a,const RASTER& b) noexcept {
 if(!a.valid||!b.valid)return false;
 for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x){
  const auto p=a.pixels[y][x],q=b.pixels[y][x];
  if(p.r!=q.r||p.g!=q.g||p.b!=q.b||p.a!=q.a)return false;
 }
 return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
