/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_ARRI_XX_R32.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace X=GLONASS::BIOFIZZ::ARRI_XX_R32;namespace P=X::P;namespace M=X::M;namespace R=X::R;
namespace B=M::B;namespace D=M::D;using S=M::Result;
constexpr bool modes() noexcept {
 P::Settings s{};bool mode{};
 for(unsigned i=0;i<P::feature_count;++i)for(unsigned j=0;j<3;++j){
  const auto f=static_cast<P::Feature>(i);const auto a=static_cast<P::Axis>(j);
  if(!P::effective(s,f,a,mode)||mode)return false;
  s.supine=true;if(!P::effective(s,f,a,mode)||!mode)return false;
  if(!P::set_feature(s,f,{true,false})||!P::effective(s,f,a,mode)||mode)return false;
  if(!P::set_axis(s,f,a,{true,true})||!P::effective(s,f,a,mode)||!mode)return false;
  if(!P::set_axis(s,f,a,{})||!P::set_feature(s,f,{}))return false;
  s.supine=false;
 }
 return !P::effective(s,P::Feature::COUNT,P::Axis::X,mode);
}
constexpr bool sweep() noexcept {
 P::Settings s{};const P::Scope scope{1,2,3,4};
 P::SweepRequest q{};q.unit=1;q.center=100;q.spread=20;q.minimum=0;q.maximum=200;q.count=5;
 for(unsigned i=0;i<5;++i)q.weight[i]=1;
 P::Sweep a{},b{};const auto f=P::Feature::FREQUENCY_DISTRIBUTION;
 if(P::plan(s,scope,f,P::Axis::X,q,a)!=P::Status::PASS||a.sample[0].n!=720||
 a.sample[4].n!=880||a.sample[0].d!=8||a.weighted_center.n!=4000||a.weighted_center.d!=40)return false;
 s.supine=true;
 if(P::plan(s,scope,f,P::Axis::X,q,b)!=P::Status::PASS||b.sample[0].n!=480||
 b.sample[4].n!=1120||b.weighted_center.n!=4000)return false;
 q.minimum=80;if(P::plan(s,scope,f,P::Axis::X,q,b)!=P::Status::HOLD||b.sample[0].n!=480)return false;
 q.weight[5]=1; // invalid inactive field: use an otherwise admissible range
 q.minimum=0;
 return P::plan(s,scope,f,P::Axis::X,q,b)==P::Status::REJECTED&&b.sample[0].n==480;
}
static_assert(modes());static_assert(sweep());
int main(){
 if(!modes()||!sweep())return 1;
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return 2;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,-1)!=S::PASS)return 3;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 M::T::Request q{};q.family[0]={3,1,3};q.family[1]={0,2,2};q.family[2]={0,5,3};
 q.count=63;for(unsigned i=0;i<63;++i)q.third[i]={7,i+1,static_cast<M::I>(i)-31};
 const R::Frame f{7,10,20,{0,0,0}};const P::Scope scope{1,7,3,4};
 P::Settings settings{};X::Preview a{},b{};
 if(X::preview(m,s,q,{7,8,8},f,false,false,settings,scope,a)!=S::PASS||
 a.island[0].inside!=61||a.count!=63||a.baseline.lifecycle_status!=S::HOLD)return 4;
 settings.supine=true;
 if(X::preview(m,s,q,{7,8,8},f,false,false,settings,scope,b)!=S::PASS||
 b.island[0].inside!=63||b.count!=63||b.island[0].radius2.n!=96||
 a.island[0].radius2.n!=6||b.publish_authorized||b.native_accepted)return 5;
 for(unsigned i=0;i<63;++i){
  const auto& x=a.baseline.reasonable.active.node[i];const auto& y=b.baseline.reasonable.active.node[i];
  if(x.id!=y.id||x.source!=y.source||x.parent!=y.parent||!R::same(x.point,y.point))return 6;
 }
 if(!P::set_feature(settings,P::Feature::I_SPACE_A3,{true,false})||
 X::preview(m,s,q,{7,8,8},f,false,true,settings,scope,b)!=S::PASS||
 b.island[0].inside!=61||!b.island[1].context.supine||b.baseline.lifecycle_status!=S::PASS)return 7;
 return 0;
}
