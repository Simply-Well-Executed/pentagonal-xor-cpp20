/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// FLOMOTION: XY-folded logical instruments. No BIOFIZZ dependency.
namespace GLONASS::FLOMOTION_R01 {
using U=unsigned long long;using I=long long;using B=unsigned char;
static_assert(sizeof(U)==8&&sizeof(I)==8&&sizeof(B)==1);
inline constexpr U side_max=16,capacity=256;
enum class Status:U {PASS,HOLD,REJECTED};
namespace PiPiPi {
struct Layout {U outer{},inner{};};
struct XY {U x{},y{};};
struct Address {U frame{},x{},y{};};
constexpr bool valid(Layout l) noexcept {return l.outer&&l.outer<=side_max&&l.inner&&l.inner<=l.outer;}
constexpr U anna(Layout l) noexcept {if(!valid(l))return 0;const U q=l.outer/l.inner;return q*q;}
constexpr Status fold(Layout l,Address a,XY& out) noexcept {
 if(!valid(l)||a.frame>=anna(l)||a.x>=l.inner||a.y>=l.inner)return Status::REJECTED;
 const U q=l.outer/l.inner;
 out={a.x*q+a.frame%q,a.y*q+a.frame/q};return Status::PASS;
}
constexpr Status unfold(Layout l,XY p,Address& out) noexcept {
 if(!valid(l)||p.x>=l.outer||p.y>=l.outer)return Status::REJECTED;
 const U q=l.outer/l.inner;
 if(p.x>=q*l.inner||p.y>=q*l.inner)return Status::HOLD;
 out={(p.y%q)*q+p.x%q,p.x/q,p.y/q};return Status::PASS;
}
}
namespace ZCLINE {
// Resolved opaque sample, not an actual depth-test implementation.
// Owner zero is reserved for UNOBSERVED; background needs its own owner ID.
enum class Evidence:B {UNOBSERVED,OBSERVED};
struct Cell {Evidence evidence{};B intensity{};I depth{};U owner{};};
struct Key {U source{},protocol{},unit{},camera{},frame{},tick{};};
struct Frame {Key key{};U width{},height{};Cell cell[capacity]{};};
constexpr bool valid(const Frame& f) noexcept {
 const auto k=f.key;
 if(!k.source||!k.protocol||!k.unit||!k.camera||!k.frame||
    !f.width||f.width>side_max||!f.height||f.height>side_max)return false;
 for(U i=0;i<f.width*f.height;++i){
  const auto c=f.cell[i];
  if(c.evidence==Evidence::OBSERVED){
   if(!c.owner||c.depth<-1000000||c.depth>1000000)return false;
  }else if(c.evidence!=Evidence::UNOBSERVED||c.owner||c.depth||c.intensity)return false;
 }
 return true;
}
constexpr bool comparable(const Frame& a,const Frame& b) noexcept {
 return a.key.source==b.key.source&&a.key.protocol==b.key.protocol&&a.key.unit==b.key.unit&&
 a.key.frame!=b.key.frame&&a.key.tick<b.key.tick&&a.width==b.width&&a.height==b.height;
}
constexpr bool same(Cell a,Cell b) noexcept {
 return a.evidence==Evidence::OBSERVED&&b.evidence==Evidence::OBSERVED&&
 a.owner==b.owner&&a.depth==b.depth&&a.intensity==b.intensity;
}
}
namespace ANOVO {
struct Ratio {I n{};U d{1};}; // exact unreduced rational, denominator nonzero
enum class Coverage:B {EMPTY,SAMPLE,COMPLETE_DECLARED_LATTICE};
struct Stats {U n{},expected{};I sum{},squares{},dispersion{};
 Ratio sample_average{},observed_variance{},sample_variance{};
 bool average_present{},sample_variance_present{};Coverage coverage{};};
// n<=256, intensity or residual |x|<=255: n*Q and S*S <= 2^32.
// Descriptive sample variance; no independence/inference or trajectory claim.
constexpr Stats finish(U n,U expected,I s,I q) noexcept {
 Stats w{};w.n=n;w.expected=expected;w.sum=s;w.squares=q;
 if(!n)return w;
 w.coverage=n==expected?Coverage::COMPLETE_DECLARED_LATTICE:Coverage::SAMPLE;
 w.dispersion=I(n)*q-s*s;
 w.sample_average={s,n};w.average_present=true;
 w.observed_variance={w.dispersion,n*n};
 if(n>1){w.sample_variance={w.dispersion,n*(n-1)};w.sample_variance_present=true;}
 return w;
}
constexpr Status spatial(const ZCLINE::Frame& f,Stats& out) noexcept {
 if(!ZCLINE::valid(f))return Status::REJECTED;
 U n=0;I s=0,q=0;
 for(U i=0;i<f.width*f.height;++i)if(f.cell[i].evidence==ZCLINE::Evidence::OBSERVED){
  const I v=f.cell[i].intensity;++n;s+=v;q+=v*v;
 }
 out=finish(n,f.width*f.height,s,q);return Status::PASS;
}
// Matched image-coordinate residual only. Camera mismatch cannot be treated
// as object motion. Even matched camera does not establish material tracking.
constexpr Status residual(const ZCLINE::Frame& a,const ZCLINE::Frame& b,Stats& out) noexcept {
 if(!ZCLINE::valid(a)||!ZCLINE::valid(b)||!ZCLINE::comparable(a,b))return Status::REJECTED;
 if(a.key.camera!=b.key.camera)return Status::HOLD;
 U n=0;I s=0,q=0;
 for(U i=0;i<a.width*a.height;++i)
  if(a.cell[i].evidence==ZCLINE::Evidence::OBSERVED&&b.cell[i].evidence==ZCLINE::Evidence::OBSERVED){
   const I v=I(b.cell[i].intensity)-I(a.cell[i].intensity);++n;s+=v;q+=v*v;
  }
 out=finish(n,a.width*a.height,s,q);return Status::PASS;
}
struct Direction {U x_pairs{},y_pairs{},x_square{},y_square{};};
constexpr Status gradients(const ZCLINE::Frame& f,Direction& out) noexcept {
 if(!ZCLINE::valid(f))return Status::REJECTED;
 Direction w{};
 for(U y=0;y<f.height;++y)for(U x=0;x<f.width;++x){
  const U i=y*f.width+x;const auto c=f.cell[i];
  if(c.evidence!=ZCLINE::Evidence::OBSERVED)continue;
  if(x+1<f.width&&f.cell[i+1].evidence==ZCLINE::Evidence::OBSERVED){
   const I d=I(c.intensity)-I(f.cell[i+1].intensity);++w.x_pairs;w.x_square+=U(d*d);
  }
  if(y+1<f.height&&f.cell[i+f.width].evidence==ZCLINE::Evidence::OBSERVED){
   const I d=I(c.intensity)-I(f.cell[i+f.width].intensity);++w.y_pairs;w.y_square+=U(d*d);
  }
 }
 out=w;return Status::PASS;
}
}
namespace SHRUG {
enum class Action:B {RESOLVE,REUSE,REDRAW};
struct Plan {ZCLINE::Key before{},after{};U width{},height{};
 Action cell[capacity]{};U resolve{},reuse{},redraw{};};
// Reuse only a pair of observed, identical resolved output tuples with the
// same camera. RESOLVE is work, not invisibility. No reference eviction.
// Input must come from trusted complete raster semantics; no early occlusion proof.
constexpr Status plan(const ZCLINE::Frame& a,const ZCLINE::Frame& b,Plan& out) noexcept {
 if(!ZCLINE::valid(a)||!ZCLINE::valid(b)||!ZCLINE::comparable(a,b))return Status::REJECTED;
 Plan w{};w.before=a.key;w.after=b.key;w.width=a.width;w.height=a.height;
 for(U i=0;i<a.width*a.height;++i){
  if(a.cell[i].evidence!=ZCLINE::Evidence::OBSERVED||b.cell[i].evidence!=ZCLINE::Evidence::OBSERVED){
   ++w.resolve;w.cell[i]=Action::RESOLVE;
  }else if(a.key.camera==b.key.camera&&ZCLINE::same(a.cell[i],b.cell[i])){
   ++w.reuse;w.cell[i]=Action::REUSE;
  }else{++w.redraw;w.cell[i]=Action::REDRAW;}
 }
 out=w;return Status::PASS;
}
}
namespace OCTANE {
struct Work {U cells{},reuse{},redraw{},resolve{};};
constexpr Status account(const SHRUG::Plan& p,Work& out) noexcept {
 if(!p.width||p.width>side_max||!p.height||p.height>side_max)return Status::REJECTED;
 Work w{};w.cells=p.width*p.height;
 for(U i=0;i<w.cells;++i){
  switch(p.cell[i]){
   case SHRUG::Action::REUSE:++w.reuse;break;
   case SHRUG::Action::REDRAW:++w.redraw;break;
   case SHRUG::Action::RESOLVE:++w.resolve;break;
   default:return Status::REJECTED;
  }
 }
 if(w.reuse!=p.reuse||w.redraw!=p.redraw||w.resolve!=p.resolve)return Status::REJECTED;
 out=w;return Status::PASS;
}
// No cycles, energy or performance inferred from action counts.
}
struct XYFold {ANOVO::Stats before{},after{},residual{};bool residual_present{};
 ANOVO::Direction direction{};SHRUG::Plan plan{};OCTANE::Work work{};};
constexpr Status hypernova(const ZCLINE::Frame& a,const ZCLINE::Frame& b,XYFold& out) noexcept {
 XYFold w{};
 if(ANOVO::spatial(a,w.before)!=Status::PASS||ANOVO::spatial(b,w.after)!=Status::PASS||
    ANOVO::gradients(b,w.direction)!=Status::PASS||SHRUG::plan(a,b,w.plan)!=Status::PASS||
    OCTANE::account(w.plan,w.work)!=Status::PASS)return Status::REJECTED;
 const auto r=ANOVO::residual(a,b,w.residual);
 if(r==Status::REJECTED)return r;
 w.residual_present=r==Status::PASS&&w.residual.average_present;
 out=w;return Status::PASS;
}
constexpr bool grid_fixture() noexcept {
 using namespace PiPiPi;
 const Layout l{10,3};if(anna(l)!=9)return false;
 bool seen[100]{};
 for(U f=0;f<9;++f)for(U y=0;y<3;++y)for(U x=0;x<3;++x){
  XY p{};Address a{};
  if(fold(l,{f,x,y},p)!=Status::PASS||seen[p.y*10+p.x]||
     unfold(l,p,a)!=Status::PASS||a.frame!=f||a.x!=x||a.y!=y)return false;
  seen[p.y*10+p.x]=true;
 }
 U unused=0;
 for(U y=0;y<10;++y)for(U x=0;x<10;++x){
  Address a{99,99,99};const auto s=unfold(l,{x,y},a);
  if(!seen[y*10+x]){if(s!=Status::HOLD||a.frame!=99)return false;++unused;}
  else if(s!=Status::PASS)return false;
 }
 return unused==19;
}
constexpr bool observation_fixture() noexcept {
 using namespace ZCLINE;
 Frame a{},b{};a.key={1,2,3,4,5,0};b.key={1,2,3,4,6,1};
 a.width=b.width=2;a.height=b.height=2;
 a.cell[0]=b.cell[0]={Evidence::OBSERVED,0,1,1};
 a.cell[1]={Evidence::OBSERVED,20,2,2};b.cell[1]={Evidence::OBSERVED,40,2,2};
 a.cell[2]=b.cell[2]={Evidence::OBSERVED,80,3,3};
 b.cell[3]={Evidence::OBSERVED,40,4,4};
 XYFold w{};
 if(hypernova(a,b,w)!=Status::PASS||w.before.n!=3||w.before.sum!=100||
    w.before.dispersion!=10400||w.before.coverage!=ANOVO::Coverage::SAMPLE||
    w.after.coverage!=ANOVO::Coverage::COMPLETE_DECLARED_LATTICE||
    !w.residual_present||w.residual.sum!=20||w.residual.dispersion!=800||
    w.work.reuse!=2||w.work.redraw!=1||w.work.resolve!=1||
    w.direction.x_pairs!=2||w.direction.y_pairs!=2||
    w.direction.x_square!=3200||w.direction.y_square!=6400)return false;
 b.key.camera=7;
 if(hypernova(a,b,w)!=Status::PASS||w.residual_present||w.work.reuse||w.work.redraw!=3)return false;
 b.key.tick=0;
 if(hypernova(a,b,w)!=Status::REJECTED||w.work.redraw!=3)return false;
 ANOVO::Stats empty{};
 Frame e{};e.key=a.key;e.width=e.height=1;
 return ANOVO::spatial(e,empty)==Status::PASS&&!empty.average_present&&
    empty.coverage==ANOVO::Coverage::EMPTY;
}
static_assert(grid_fixture());
static_assert(observation_fixture());
inline constexpr bool RELEASE_HOLD=true;
} // namespace GLONASS::FLOMOTION_R01
