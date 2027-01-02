// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_TYEAR_R39.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace D=GLONASS::BIOFIZZ::TYEAR_R39;namespace T=D::T;namespace R=D::R;namespace J=D::J;namespace B=D::B;
using S=T::Status;using O=T::Op;
constexpr D::Context ctx{7,8,9,D::Kind::SCALAR,D::Policy::AUTO};
constexpr bool same(T::Ratio a,T::Ratio b){return a.n==b.n&&a.d==b.d;}
constexpr bool tag_fixture(){
 D::C::FRAME f{};if(D::seal(ctx,O::ADD,D::Reason::WIDTH,f)!=S::PASS)return false;
 for(unsigned m=0;m<32;++m){
  unsigned count=0;auto p=f;
  for(unsigned k=0;k<5;++k)if(m&(1u<<k))++count;
  else for(unsigned j=0;j<11;++j)p.byte[k*11+j]=0xa5;
  if(D::open(ctx,O::ADD,D::Reason::WIDTH,p,m)!=(count>=3?S::PASS:S::HOLD))return false;
 }
 auto stale=ctx;stale.generation++;
 auto bad=f;bad.byte[0]^=1;
 return D::open(stale,O::ADD,D::Reason::WIDTH,f,31)==S::REJECTED&&
 D::open(ctx,O::SUB,D::Reason::WIDTH,f,31)==S::REJECTED&&
 D::open(ctx,O::ADD,D::Reason::WIDTH,bad,31)==S::REJECTED&&
 D::open(ctx,O::ADD,D::Reason::WIDTH,f,32)==S::REJECTED;
}
constexpr bool route_fixture(){
 T::Ratio v{};D::Receipt receipt{};
 if(D::eval(ctx,O::ADD,{1,6},{1,15},v,receipt)!=S::PASS||!same(v,{7,30})||
 receipt.route!=D::Route::DAGGER||receipt.label)return false;
 auto forced=ctx;forced.policy=D::Policy::INDUCE_JIE;
 if(D::eval(forced,O::ADD,{1,6},{1,15},v,receipt)!=S::PASS||!same(v,{7,30})||
 receipt.route!=D::Route::JIE_WIDE||receipt.reason!=D::Reason::INDUCED||receipt.label!=D::wide_label)return false;
 if(D::eval(ctx,O::DIV,{1,1},{0,1},v,receipt)!=S::REJECTED||!same(v,{7,30})||
 receipt.reason!=D::Reason::INDUCED)return false;
 R::RATIONAL<3> a{},b{},z{};
 if(R::make(false,~0ULL,1,a)!=R::STATE::EXACT||R::make(false,1,1,b)!=R::STATE::EXACT||
 D::eval(ctx,O::ADD,a,b,z,receipt)!=S::PASS||receipt.reason!=D::Reason::WIDTH||
 z.numerator.limb[0]||z.numerator.limb[1]||z.numerator.limb[2]!=1)return false;
 R::RATIONAL<1> small{},one{},keep{};
 if(R::make(false,4294967295ULL,1,small)!=R::STATE::EXACT||R::make(false,1,1,one)!=R::STATE::EXACT||
 D::eval(ctx,O::ADD,small,one,keep,receipt)!=S::HOLD||!J::equal(keep,false,0,1)||
 receipt.reason!=D::Reason::WIDTH)return false;
 return true;
}
constexpr bool adapters(){
 auto c=ctx;c.kind=D::Kind::LONGA;
 J::LONGA<2> l{};l.unit=7;J::JEWEL<2> j{};j.record=9;j.source=7;j.unit=7;
 J::TINGZ t{};t.budget={B::UNIT::LOGICAL_TING,1,0,1,0};J::RECEIPT<2> e{};D::Receipt route{};
 if(R::make(false,1,6,j.value)!=R::STATE::EXACT||D::append(c,l,j,t,l,t,e,route)!=R::STATE::EXACT||
 l.count!=1||!J::equal(l.value,false,1,6))return false;
 ++j.record;++c.ticket;
 if(D::append(c,l,j,t,l,t,e,route)!=R::STATE::HOLD||l.count!=1||e.input.record!=9)return false;
 c.kind=D::Kind::JEWLA;c.ticket=j.record;J::Q<2> sum{};
 if(D::jewel_sum(c,j,j,sum,route)!=S::PASS||!J::equal(sum,false,1,3))return false;
 c.kind=D::Kind::ZED;milletstoned::Point delta{};D::Receipt r[2]{};
 if(D::zed(c,{1,2},{-3,-4},delta,r)!=S::PASS||delta.x!=-4||delta.y!=-6)return false;
 c.kind=D::Kind::POINT;D::U i{};
 if(D::point_index(c,{D::G::EDGE-1,D::G::EDGE-1,D::G::EDGE-1},i)!=S::PASS||i!=D::G::CUBE-1)return false;
 c.kind=D::Kind::VECTORLONGA;D::V::Operand a{7,8,9,{{{1,2,3}},2}},b{10,8,9,{{{4,5,6}},3}};
 T::Ratio v{};return D::dot(c,a,b,v)==S::PASS&&same(v,{16,3});
}
static_assert(tag_fixture());
static_assert(route_fixture());
static_assert(adapters());
int main(){
 if(!tag_fixture()||!route_fixture()||!adapters())return 1;
 auto forced=ctx;forced.policy=D::Policy::INDUCE_JIE;
 for(T::I i=-12;i<=12;++i)for(T::I j=-12;j<=12;++j)for(unsigned k=2;k<=5;++k){
  const auto op=static_cast<O>(k);T::Ratio a{},b{};D::Receipt x{},y{};
  const auto s=D::eval(ctx,op,{i,7},{j,11},a,x),t=D::eval(forced,op,{i,7},{j,11},b,y);
  if(s!=t||(s==S::PASS&&!same(a,b)))return 2;
 }
 return 0;
}
