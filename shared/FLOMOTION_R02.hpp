/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "FLOMOTION_R01.hpp"
// Exact finite-increment witness. Standalone XY; no BIOFIZZ dependency.
namespace GLONASS::FLOMOTION_R02 {
namespace F=::GLONASS::FLOMOTION_R01;
using U=F::U; using I=F::I; using B=F::B; using Status=F::Status;
inline constexpr I bound=1000000;
inline constexpr U track_max=16,tick_span_max=1000000;
struct Product {
 I x{},y{},next_x{},next_y{},before{},after{},dx{},dy{};
 I x_term{},y_term{},mixed{},linear{},delta{};
};
constexpr bool bounded(I v) noexcept {return v>=-bound&&v<=bound;}
// The first-order differential is not the finite increment.
// Each coordinate <= 10^6 in magnitude; each increment <= 2*10^6.
// All intermediate terms and sums are far below signed 64-bit limits.
constexpr Status product(I x,I y,I nx,I ny,Product& out) noexcept {
 if(!bounded(x)||!bounded(y)||!bounded(nx)||!bounded(ny))return Status::REJECTED;
 Product w{};w.x=x;w.y=y;w.next_x=nx;w.next_y=ny;
 w.before=x*y;w.after=nx*ny;w.dx=nx-x;w.dy=ny-y;
 w.x_term=y*w.dx;w.y_term=x*w.dy;w.mixed=w.dx*w.dy;
 w.linear=w.x_term+w.y_term;w.delta=w.after-w.before;
 if(w.linear+w.mixed!=w.delta)return Status::REJECTED;
 out=w;return Status::PASS;
}
// Bit 0=X, bit 1=Y, bit 2=T; corners 0..7 are source records.
// Unit spatial step is one lattice cell. T is an arbitrary positive tick gap.
// Coefficients are finite differences, NOT differential derivatives.
struct Cube {
 F::ZCLINE::Key before{},after{};U x{},y{},elapsed{};
 F::ZCLINE::Cell corner[8]{};
 I term[8]{},degree[4]{},delta{},linear{},mixed{};
 U changed_owner_pairs{};
};
constexpr U pop(U m) noexcept {
 U n=0;for(;m;m>>=1)n+=m&1ULL;return n;
}
constexpr Status cube(const F::ZCLINE::Frame& a,const F::ZCLINE::Frame& b,
 U x,U y,Cube& out) noexcept {
 if(!F::ZCLINE::valid(a)||!F::ZCLINE::valid(b)||!F::ZCLINE::comparable(a,b)||
    a.width<2||a.height<2||x>=a.width-1||y>=a.height-1)return Status::REJECTED;
 if(a.key.camera!=b.key.camera)return Status::HOLD;
 Cube w{};w.before=a.key;w.after=b.key;w.x=x;w.y=y;w.elapsed=b.key.tick-a.key.tick;
 for(U m=0;m<8;++m){
  const auto& f=(m&4ULL)?b:a;
  const U xx=x+(m&1ULL),yy=y+((m>>1)&1ULL);
  const auto c=f.cell[yy*f.width+xx];
  if(c.evidence!=F::ZCLINE::Evidence::OBSERVED)return Status::HOLD;
  w.corner[m]=c;
 }
 for(U m=0;m<4;++m)if(w.corner[m].owner!=w.corner[m+4].owner)++w.changed_owner_pairs;
 // Boolean-lattice Mobius transform, retaining every interaction term.
 // Each corner intensity is <=255; no signed overflow.
 for(U m=0;m<8;++m){
  for(U s=0;s<8;++s)if((s&m)==s){
   const I v=I(w.corner[s].intensity);
   w.term[m]+=((pop(m)-pop(s))&1ULL)?-v:v;
  }
  w.degree[pop(m)]+=w.term[m];
 }
 // Independently reconstruct each corner from its included terms.
 for(U m=0;m<8;++m){
  I reconstructed=0;
  for(U s=0;s<8;++s)if((s&m)==s)reconstructed+=w.term[s];
  if(reconstructed!=I(w.corner[m].intensity))return Status::REJECTED;
 }
 w.delta=I(w.corner[7].intensity)-I(w.corner[0].intensity);
 w.linear=w.degree[1];w.mixed=w.degree[2]+w.degree[3];
 if(w.linear+w.mixed!=w.delta)return Status::REJECTED;
 out=w;return Status::PASS;
}
// Model choice: a fixed image coordinate, same camera and observed owner.
// This is NOT material tracking, a population statistic or a continuous
// measured trajectory. Integral/average assume piecewise-linear intensity
// between supplied samples; the model is explicit and may be refused.
enum class Interpolation:B {UNSPECIFIED,PIECEWISE_LINEAR};
struct Sample {F::ZCLINE::Key key{};F::ZCLINE::Cell cell{};};
struct Track {
 U x{},y{},count{},elapsed{},owner{};Interpolation assumption{};
 Sample sample[track_max]{};
 I twice_integral{};
 F::ANOVO::Ratio sample_average{},modeled_integral{},modeled_time_average{},endpoint_rate{};
};
constexpr Status track(const F::ZCLINE::Frame* const* frames,U n,U x,U y,
 Interpolation assumption,Track& out) noexcept {
 if(!frames||n<2||n>track_max)return Status::REJECTED;
 if(assumption!=Interpolation::UNSPECIFIED&&assumption!=Interpolation::PIECEWISE_LINEAR)
  return Status::REJECTED;
 if(!frames[0]||!F::ZCLINE::valid(*frames[0]))return Status::REJECTED;
 const auto& first=*frames[0];
 if(x>=first.width||y>=first.height)return Status::REJECTED;
 Track w{};w.x=x;w.y=y;w.count=n;w.assumption=assumption;
 I sum=0;
 bool observed=true;
 for(U i=0;i<n;++i){
  if(!frames[i]||!F::ZCLINE::valid(*frames[i]))return Status::REJECTED;
  const auto& f=*frames[i];
  if(i&&!F::ZCLINE::comparable(*frames[i-1],f))return Status::REJECTED;
  for(U j=0;j<i;++j)if(w.sample[j].key.frame==f.key.frame)return Status::REJECTED;
  if(f.key.tick-first.key.tick>tick_span_max)return Status::REJECTED;
  const auto c=f.cell[y*f.width+x];
  if(f.key.camera!=first.key.camera||c.evidence!=F::ZCLINE::Evidence::OBSERVED)
   observed=false;
  if(!i)w.owner=c.owner;
  if(c.owner!=w.owner)observed=false;
  w.sample[i]={f.key,c};
  sum+=I(c.intensity);
  if(i){
   const U dt=f.key.tick-w.sample[i-1].key.tick;
   w.twice_integral+=I(dt)*(I(w.sample[i-1].cell.intensity)+I(c.intensity));
  }
 }
 if(!observed||assumption==Interpolation::UNSPECIFIED)return Status::HOLD;
 w.elapsed=w.sample[n-1].key.tick-first.key.tick;
 // elapsed <= 10^6, twice_integral <= 510*10^6; all exact.
 w.sample_average={sum,n};w.modeled_integral={w.twice_integral,2};
 w.modeled_time_average={w.twice_integral,2*w.elapsed};
 w.endpoint_rate={I(w.sample[n-1].cell.intensity)-I(w.sample[0].cell.intensity),w.elapsed};
 out=w;return Status::PASS;
}
struct Folded {F::Folded prior{};Cube increment{};};
constexpr Status xy_fold(const F::ZCLINE::Frame& a,const F::ZCLINE::Frame& b,
 F::PiPiPi::Layout l,U x,U y,Folded& out) noexcept {
 // R01 remains available independently for incomplete observation sets.
 if(!F::PiPiPi::valid(l)||a.width!=l.outer||a.height!=l.outer)return Status::REJECTED;
 Folded w{};const auto s=cube(a,b,x,y,w.increment);
 if(s!=Status::PASS)return s;
 if(F::xy_fold(a,b,l,w.prior)!=Status::PASS)return Status::REJECTED;
 out=w;return Status::PASS;
}
constexpr F::ZCLINE::Frame fixture_frame(bool later) noexcept {
 F::ZCLINE::Frame f{};
 f.key={1,2,3,4,later?6ULL:5ULL,later?2ULL:0ULL};f.width=f.height=2;
 const B a[4]{10,12,13,19},b[4]{15,20,21,35};
 for(U i=0;i<4;++i)f.cell[i]={F::ZCLINE::Evidence::OBSERVED,later?b[i]:a[i],I(i),i+1};
 return f;
}
constexpr bool product_fixture() noexcept {
 Product w{};
 if(product(6,4,8,3,w)!=Status::PASS||w.before!=24||w.after!=24||
    w.x_term!=8||w.y_term!=-6||w.mixed!=-2||w.linear!=2||w.delta)return false;
 if(product(-bound,bound,bound,-bound,w)!=Status::PASS||
    w.mixed!=-4000000000000LL||w.delta)return false;
 return product(bound+1,0,0,0,w)==Status::REJECTED&&w.mixed==-4000000000000LL;
}
constexpr bool cube_fixture() noexcept {
 auto a=fixture_frame(false),b=fixture_frame(true);Cube w{};
 if(cube(a,b,0,0,w)!=Status::PASS||w.delta!=25||w.linear!=10||w.mixed!=15||
    w.term[1]!=2||w.term[2]!=3||w.term[3]!=4||w.term[4]!=5||
    w.term[5]!=3||w.term[6]!=3||w.term[7]!=5||w.changed_owner_pairs)return false;
 b.cell[0].owner=9;
 if(cube(a,b,0,0,w)!=Status::PASS||w.changed_owner_pairs!=1)return false;
 b.cell[1]={};
 if(cube(a,b,0,0,w)!=Status::HOLD||w.delta!=25)return false;
 b=fixture_frame(true);b.key.camera=8;
 if(cube(a,b,0,0,w)!=Status::HOLD||w.delta!=25)return false;
 b.key.tick=0;
 return cube(a,b,0,0,w)==Status::REJECTED&&w.delta==25;
}
constexpr bool binary_cubes() noexcept {
 // All 256 binary scalar fields; explicit closed-form oracle for highest term.
 auto a=fixture_frame(false),b=fixture_frame(true);
 for(U pattern=0;pattern<256;++pattern){
  for(U i=0;i<4;++i){
   a.cell[i].intensity=static_cast<B>((pattern>>i)&1ULL);
   b.cell[i].intensity=static_cast<B>((pattern>>(i+4))&1ULL);
  }
  Cube w{};
  if(cube(a,b,0,0,w)!=Status::PASS)return false;
  const I expected=I(b.cell[3].intensity)-I(b.cell[2].intensity)-I(b.cell[1].intensity)-
   I(a.cell[3].intensity)+I(b.cell[0].intensity)+I(a.cell[2].intensity)+
   I(a.cell[1].intensity)-I(a.cell[0].intensity);
  if(w.term[7]!=expected)return false;
 }
 return true;
}
constexpr bool track_fixture() noexcept {
 auto a=fixture_frame(false),b=fixture_frame(true),c=b;
 c.key.frame=7;c.key.tick=6;c.cell[0].intensity=35;
 const F::ZCLINE::Frame* frames[]{&a,&b,&c};Track w{};
 const auto mode=Interpolation::PIECEWISE_LINEAR;
 if(track(frames,3,0,0,mode,w)!=Status::PASS||w.twice_integral!=250||
    w.sample_average.n!=60||w.sample_average.d!=3||w.modeled_time_average.n!=250||
    w.modeled_time_average.d!=12||w.endpoint_rate.n!=25||w.endpoint_rate.d!=6)return false;
 if(track(frames,3,0,0,Interpolation::UNSPECIFIED,w)!=Status::HOLD||w.twice_integral!=250)return false;
 c.cell[0].owner=9;
 if(track(frames,3,0,0,mode,w)!=Status::HOLD||w.twice_integral!=250)return false;
 c.cell[0]={};
 if(track(frames,3,0,0,mode,w)!=Status::HOLD||w.twice_integral!=250)return false;
 c=b;c.key.tick=6;c.key.frame=5;
 if(track(frames,3,0,0,mode,w)!=Status::REJECTED||w.twice_integral!=250)return false;
 c.key.frame=7;c.key.tick=tick_span_max+1;
 return track(frames,3,0,0,mode,w)==Status::REJECTED&&w.twice_integral==250;
}
constexpr bool fold_fixture() noexcept {
 auto a=fixture_frame(false),b=fixture_frame(true);Folded w{};
 if(xy_fold(a,b,{2,1},0,0,w)!=Status::PASS||w.increment.delta!=25||
    w.prior.motion.work.redraw!=4||w.prior.tiles.assigned!=4)return false;
 b.cell[3]={};
 return xy_fold(a,b,{2,1},0,0,w)==Status::HOLD&&w.increment.delta==25;
}
static_assert(product_fixture());
static_assert(cube_fixture());
static_assert(binary_cubes());
static_assert(track_fixture());
static_assert(fold_fixture());
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
} // namespace GLONASS::FLOMOTION_R02
