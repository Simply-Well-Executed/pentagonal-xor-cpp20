// SPDX-License-Identifier: 0BSD
#include "../shared/STICKYSLIDINGLONGA.hpp"
namespace L=GLONASS::STICKYSLIDINGLONGA;
namespace R=L::R;namespace P=R::P;namespace S=P::S;namespace O=S::O;namespace J=S::J;
constexpr P::PHAESTAR sample(unsigned d){
 O::JEWELA a{},b{};a.id=1;b.id=2;a.protocol=b.protocol=7;
 for(unsigned i=0;i<9;++i){
  a.chroma[i]={10+i,100,200,300,static_cast<J::CHROMA>(i),J::UNIT::USD_ANNUAL,J::EVIDENCE::EXPLORATORY,{O::I(i),1,true}};
  b.chroma[i]=a.chroma[i];b.chroma[i].id+=20;
 }
 S::GATE g[5]{};for(auto& x:g)x={true,true};
 return P::make(S::build(O::project(a,b),J::unroll(1234),g),d);
}
constexpr bool phase64(){
 for(unsigned d=1;d<=5;++d){
  R::FOLD f{};f.axes=qaeaser::identity(d);f.offset[0]=1;
  R::FOLD rev{};if(!R::inverse(f,rev))return false;
  for(unsigned n=0;n<64;++n){
   R::STATE a{},b{},c{};a.phase[0]=n;a.bits=(1ULL<<d)-1;
   if(!R::apply(f,a,b)||b.phase[0]!=(n+1)%64||!R::apply(rev,b,c)||!R::equal(a,c))return false;
  }
  qaeaser::fold old=qaeaser::identity(d);old.offset[0]=31;
  if(!R::lift(old,f)||f.offset[0]!=62)return false;
 }
 return true;
}
constexpr bool windows(){
 for(unsigned d=1;d<=5;++d){
  auto p=sample(d);R::FOLD f{};f.axes=qaeaser::identity(d);f.offset[0]=1;
  auto c=L::make(p,f);if(!L::verify(c))return false;
  for(unsigned i=1;i<=130;++i){
   if(!L::advance(c)||c.step!=i||c.count!=L::expected_count(i))return false;
   if(c.frames[i%L::CAPACITY].phase[0]!=(c.origin.phase[0]+i)%64)return false;
  }
  const L::U targets[]={0,63,64,65,130,1000000, L::MAX_STEP-1,L::MAX_STEP};
  for(auto n:targets){
   auto t=L::seek(p,f,n);unsigned q=0;
   if(!L::verify(t)||!L::rewind(t,q)||q!=1234)return false;
   if(t.frames[n%L::CAPACITY].phase[0]!=(t.origin.phase[0]+n%64)%64)return false;
   if(n==L::MAX_STEP&&L::advance(t))return false;
   if(n==L::MAX_STEP-1&&(!L::advance(t)||t.status!=L::STATUS::EXHAUSTED))return false;
  }
  c.frames[c.step%L::CAPACITY].phase[0]^=1;
  if(L::verify(c)||L::advance(c))return false;
  // Noncommuting reflection/permutation/offset route; compare iterative oracle.
  if(!qaeaser::XX(d,0,f.axes))return false;
  if(d>1){qaeaser::fold swap{};if(!qaeaser::XY(d,0,d-1,swap)||!qaeaser::compose(f.axes,swap,f.axes))return false;}
  auto t=L::make(p,f);auto expected=t.origin;
  for(unsigned i=0;i<137;++i)if(!R::apply(f,expected,expected))return false;
  auto z=L::seek(p,f,137);unsigned q=0;
  if(!L::verify(z)||!R::equal(z.frames[137%L::CAPACITY],expected)||!L::rewind(z,q)||q!=1234)return false;
 }
 return true;
}
static_assert(phase64());
// Runtime sweep authored; no native execution receipt yet.
int main(){return phase64()&&windows()?0:1;}
