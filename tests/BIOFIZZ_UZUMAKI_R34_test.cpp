/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ_ARRI_XX_R34.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace X=GLONASS::BIOFIZZ::ARRI_XX_R34;namespace S=X::S;namespace C=X::C;namespace Z=X::Z;namespace P=X::P;namespace M=X::M;using Status=C::Status;
constexpr bool fixed() noexcept {
 C::Ratio a{},b{};
 for(unsigned k=1;k<=64;++k){
  unsigned count=0;for(unsigned n=1;n<=k;++n)count+=S::Static::fractions.prefix[n][k];
  if(!count||S::fraction(k,0,a)!=Status::PASS||!C::same(a,{1,1})||
   S::fraction(k,count-1,a)!=Status::PASS||C::fraction(k,count-1,b)!=Status::PASS||!C::same(a,b)||
   S::fraction(k,count,a)!=Status::HOLD)return false;
 }
 C::PiArrangement p{};C::JigArrangement j{};
 if(S::pi(C::pi_seed,5,7,p)!=Status::PASS||p.evidence.passed!=5||
  S::jig(215,j)!=Status::PASS||j.index!=215)return false;
 Z::Triad f{},r{};
 for(unsigned i=0;i<=12;++i){
  if(!Z::triad({0,1,12,12},12-i,false,f)||!Z::triad({0,1,12,12},i,true,r))return false;
  for(unsigned k=0;k<3;++k){
   const auto x=f.lane[k],y=r.lane[2-k];
   if(x.role!=y.role||x.numerator!=y.numerator||x.denominator!=y.denominator||
    x.source_tick!=y.source_tick||x.direction!=-y.direction)return false;
  }
 }
 return true;
}
static_assert(fixed());
int main(){
 if(!fixed())return 1;
 for(unsigned i=0;i<2519;++i){
  C::Ratio a{},b{};if(S::fraction(64,i,a)!=Status::PASS||C::fraction(64,i,b)!=Status::PASS||!C::same(a,b))return 2;
 }
 const C::Ratio half[3]={{1,2},{-1,3},{1,4}};S::Members set{};
 if(S::members(7,half,set)!=Status::PASS||set.evaluated!=12||set.count!=64)return 3;
 for(unsigned i=0;i<64;++i){C::Member m{};if(C::member({7,i+1,i==63},half,m)!=Status::PASS)return 4;
  for(unsigned k=0;k<3;++k)if(!C::same(m.axis[k].value,set.member[i].axis[k].value))return 5;}
 P::Settings settings{};P::Scope scope{1,7,3,4};
 for(unsigned i=0;i<P::feature_count;++i)for(unsigned j=0;j<3;++j){
  Z::ContextPair a{};if(!Z::pair(settings,scope,static_cast<P::Feature>(i),static_cast<P::Axis>(j),a)||
   a.alpine.supine||!a.supine.supine)return 6;
 }
 P::SweepRequest sw{};sw.unit=1;sw.center=100;sw.spread=20;sw.minimum=0;sw.maximum=200;sw.count=3;
 sw.weight[0]=sw.weight[1]=sw.weight[2]=1;Z::SweepPair pair{};
 if(Z::sweep(settings,scope,P::Feature::FREQUENCY_DISTRIBUTION,P::Axis::Z,sw,pair)!=P::Status::PASS||
  pair.alpine.sample[0].n!=360||pair.supine.sample[0].n!=240)return 7;
 M::B::Map m{};if(!M::B::initialize(7,1,1,-1,m))return 8;
 for(unsigned i=2;i<=31;++i)if(M::B::children(m,i,1,-1)!=X::Result::PASS)return 9;
 M::D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 M::T::Request q{};q.family[0]={3,1,3};q.family[1]={0,2,2};q.family[2]={0,5,3};
 q.count=63;for(unsigned i=0;i<63;++i)q.third[i]={7,i+1,static_cast<M::I>(i)-31};
 X::X::Request req{{{31789,10000},{355,113},{22,7}},{{1,2},{1,3},{1,4}},5,7,215};
 X::Preview p{};
 if(X::preview(m,s,q,{7,8,8},{7,10,20,{0,0,0}},false,false,settings,scope,req,{0,1,12,12},3,p)!=X::Result::PASS||
 p.count!=63||p.baseline.custody!=64||p.trig_evaluations!=12||p.island[0].inside[0]!=61||
 p.island[0].inside[1]!=63||p.forward.lane[0].source_tick!=3||p.anti.lane[2].source_tick!=9||
 p.native_accepted||p.publish_authorized)return 10;
 return 0;
}
