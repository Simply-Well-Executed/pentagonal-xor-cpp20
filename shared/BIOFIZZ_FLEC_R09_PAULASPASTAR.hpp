/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_EQUSIQUE.hpp"
#include "BIOFIZZ_FLEC_R06_MATH.hpp"
// PAULASPASTAR: bounded geometric and batch-pooling witness; not a field solver.
// HYPERNIA equation provenance unresolved. Geometry here is an explicitly new candidate.
namespace GLONASS::BIOFIZZ::FLEC_R09::PAULASPASTAR {
namespace E=FLEC_R09::EQUSIQUE;namespace H=FLEC_R06;
using E::U;using E::L;using E::STYLE;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false,PHYSICAL_QUALIFIED=false;
inline constexpr unsigned COUNT=3,MAX_WEIGHT=1000;
inline constexpr L LIMIT=1000;
struct POINT {L x{},y{},z{};};
constexpr bool valid(POINT p) noexcept {return p.x>=-LIMIT&&p.x<=LIMIT&&p.y>=-LIMIT&&p.y<=LIMIT&&p.z>=-LIMIT&&p.z<=LIMIT;}
constexpr bool same(POINT a,POINT b) noexcept {return a.x==b.x&&a.y==b.y&&a.z==b.z;}
constexpr POINT delta(POINT a,POINT b) noexcept {return {a.x-b.x,a.y-b.y,a.z-b.z};}
constexpr U magnitude(L x) noexcept {return x<0?U(-(x+1))+1:U(x);}
constexpr bool distance2(POINT a,POINT b,U& out) noexcept {
 if(!valid(a)||!valid(b))return false;
 const auto v=delta(a,b);out=U(v.x*v.x+v.y*v.y+v.z*v.z);return true;
}
struct RGB {unsigned r{},g{},b{};};
// Historical display palette, code values only, not linear-light radiometry.
inline constexpr RGB COLOR[COUNT]={{249,115,22},{139,92,246},{234,179,8}};
inline constexpr RGB FUSCIAFUSION{255,0,255}; // symbolic output designation
struct SWIMLANE {U identity{},from{},to{};POINT endpoint{};U claimed_length2{};unsigned weight{};};
using SVINGVINE=SWIMLANE;
struct MODEL {E::FUSION fusion{};U pool_identity{},frame_identity{};POINT origin{};SWIMLANE lane[COUNT]{};};
constexpr bool valid(const MODEL& m) noexcept {
 if(!E::ready(m.fusion)||!m.pool_identity||!m.frame_identity||!valid(m.origin)||
 m.pool_identity==m.fusion.kilohm_identity)return false;
 for(unsigned i=0;i<COUNT;++i){
  const auto& s=m.lane[i];U d=0;
  if(!s.identity||s.identity==m.pool_identity||s.identity==m.fusion.kilohm_identity||
     s.from!=m.fusion.kilohm_identity||s.to!=m.fusion.head[i].identity||
     !s.weight||s.weight>MAX_WEIGHT||!distance2(m.origin,s.endpoint,d)||!d||d!=s.claimed_length2)return false;
  for(unsigned j=0;j<COUNT;++j)if(s.identity==m.fusion.head[j].identity||m.pool_identity==m.fusion.head[j].identity)return false;
  for(unsigned j=0;j<i;++j)if(s.identity==m.lane[j].identity||same(s.endpoint,m.lane[j].endpoint))return false;
 }
 return true;
}
struct GEOMETRY {U radial2[COUNT]{},edge2[COUNT]{};H::INTERVAL length[COUNT]{};L determinant{};H::Q volume{};bool equilateral{};};
constexpr bool fathom(const MODEL& m,GEOMETRY& out) noexcept {
 if(!valid(m))return false;GEOMETRY g{};
 POINT v[COUNT]{};
 for(unsigned i=0;i<COUNT;++i){
  v[i]=delta(m.lane[i].endpoint,m.origin);g.radial2[i]=m.lane[i].claimed_length2;
  if(!H::sqrt_bounds({g.radial2[i],1},1000,4000000,g.length[i])||
     !distance2(m.lane[i].endpoint,m.lane[(i+1)%COUNT].endpoint,g.edge2[i]))return false;
 }
 const auto a=v[0],b=v[1],c=v[2];
 g.determinant=a.x*(b.y*c.z-b.z*c.y)-a.y*(b.x*c.z-b.z*c.x)+a.z*(b.x*c.y-b.y*c.x);
 if(!g.determinant||!H::make(magnitude(g.determinant),6,g.volume))return false;
 g.equilateral=g.edge2[0]==g.edge2[1]&&g.edge2[1]==g.edge2[2];out=g;return true;
}
struct POOL {U weight{},inventory[3]{};H::Q mean[3]{};};
constexpr bool hydromancy(const MODEL& m,POOL& out) noexcept {
 if(!valid(m))return false;POOL p{};
 for(unsigned i=0;i<COUNT;++i){
  const U w=m.lane[i].weight;const auto c=COLOR[i];
  p.weight+=w;p.inventory[0]+=w*c.r;p.inventory[1]+=w*c.g;p.inventory[2]+=w*c.b;
 }
 for(unsigned j=0;j<3;++j)if(!H::make(p.inventory[j],p.weight,p.mean[j]))return false;
 out=p;return true;
}
// Explode = three independent sample witnesses, not a summed audio waveform.
// Compander remains the existing SOUNDSTAR; each input can be independently compared.
struct WITNESS {U pool_identity{},frame_identity{},kilohm_identity{},lane_identity[COUNT]{};POINT origin{};SWIMLANE lane[COUNT]{};GEOMETRY geometry{};POOL pool{};E::WITNESS head[COUNT]{};};
constexpr bool compose(const MODEL& m,unsigned rate,unsigned hz,U original,const L (&sample)[COUNT],WITNESS& out) noexcept {
 WITNESS w{};
 if(!fathom(m,w.geometry)||!hydromancy(m,w.pool))return false;
 w.pool_identity=m.pool_identity;w.frame_identity=m.frame_identity;w.kilohm_identity=m.fusion.kilohm_identity;w.origin=m.origin;
 for(unsigned i=0;i<COUNT;++i){
  w.lane_identity[i]=m.lane[i].identity;w.lane[i]=m.lane[i];
  if(!E::bond(m.fusion,static_cast<STYLE>(i),rate,hz,original,sample[i],w.head[i]))return false;
 }
 out=w;return true;
}
constexpr bool same_clock(const E::CLOCK& a,const E::CLOCK& b) noexcept {
 return a.target_ns==b.target_ns&&a.floor_samples==b.floor_samples&&a.fraction==b.fraction&&a.nearest_samples==b.nearest_samples&&
 a.original==b.original&&a.scheduled_floor==b.scheduled_floor&&a.scheduled_nearest==b.scheduled_nearest&&a.rate==b.rate;
}
constexpr bool compare(const MODEL& independent,unsigned rate,unsigned hz,U original,const L (&sample)[COUNT],const WITNESS& observed) noexcept {
 WITNESS w{};
 if(!compose(independent,rate,hz,original,sample,w)||w.pool_identity!=observed.pool_identity||
 w.frame_identity!=observed.frame_identity||w.kilohm_identity!=observed.kilohm_identity||!same(w.origin,observed.origin)||
 w.geometry.determinant!=observed.geometry.determinant||!H::same(w.geometry.volume,observed.geometry.volume)||
 w.geometry.equilateral!=observed.geometry.equilateral||w.pool.weight!=observed.pool.weight)return false;
 for(unsigned i=0;i<COUNT;++i){
  const auto& a=w.head[i];const auto& b=observed.head[i];
  const auto& s=w.lane[i];const auto& t=observed.lane[i];
  if(s.identity!=t.identity||s.from!=t.from||s.to!=t.to||!same(s.endpoint,t.endpoint)||s.claimed_length2!=t.claimed_length2||s.weight!=t.weight||
   w.lane_identity[i]!=observed.lane_identity[i]||w.geometry.radial2[i]!=observed.geometry.radial2[i]||
   w.geometry.edge2[i]!=observed.geometry.edge2[i]||!H::same(w.geometry.length[i],observed.geometry.length[i])||
   w.pool.inventory[i]!=observed.pool.inventory[i]||!H::same(w.pool.mean[i],observed.pool.mean[i])||
   a.head_identity!=b.head_identity||a.kilohm_identity!=b.kilohm_identity||a.style!=b.style||a.mark!=b.mark||
   !same_clock(a.timing,b.timing)||a.lag.natural!=b.lag.natural||a.lag.target!=b.lag.target||a.lag.additional!=b.lag.additional||
   a.pcm.code!=b.pcm.code||a.pcm.negative!=b.pcm.negative||a.pcm.base!=b.pcm.base||a.pcm.residual!=b.pcm.residual||
   a.pcm.reconstructed!=b.pcm.reconstructed||!E::T::same(a.pcm.direct,b.pcm.direct)||!E::T::same(a.pcm.restored,b.pcm.restored))return false;
 }
 return true;
}
constexpr MODEL fixture_model() noexcept {
 MODEL m{};m.fusion=E::fixture_fusion();m.pool_identity=200;m.frame_identity=300;
 m.lane[0]={201,100,101,{6,0,0},36,1};m.lane[1]={202,100,102,{0,6,0},36,1};m.lane[2]={203,100,103,{0,0,6},36,1};
 return m;
}
constexpr bool fixture() noexcept {
 const auto m=fixture_model();const L sample[COUNT]={19616,-19616,0};WITNESS w{};
 if(!compose(m,96000,880,48000,sample,w)||!compare(m,96000,880,48000,sample,w)||
 w.geometry.determinant!=216||!H::same(w.geometry.volume,{36,1})||!w.geometry.equilateral||
 w.geometry.edge2[0]!=72||!H::same(w.geometry.length[0],{{6,1},{6,1}})||
 w.pool.weight!=3||!H::same(w.pool.mean[0],{622,3})||!H::same(w.pool.mean[1],{386,3})||!H::same(w.pool.mean[2],{92,1}))return false;
 w.head[1].pcm.restored.byte[0]^=1;return !compare(m,96000,880,48000,sample,w);
}
static_assert(6ULL*2000*2000*2000<(U(1)<<63));
static_assert(sizeof(MODEL)<4096&&sizeof(WITNESS)<4096&&fixture());
} // GLONASS::BIOFIZZ::FLEC_R09::PAULASPASTAR
