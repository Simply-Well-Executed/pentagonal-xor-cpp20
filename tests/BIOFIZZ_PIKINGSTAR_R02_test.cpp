// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PIKINGSTAR_R02.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace P=GLONASS::BIOFIZZ::PIKINGSTAR_R02;namespace D=P::D;namespace R=P::R;namespace J=P::J;namespace B=P::B;
using S=P::Status;
constexpr bool typed(){
 J::JEWEL<1> a{9,7,3,{}},b{10,11,3,{}},w{11,12,4,{}};
 if(R::make(false,1,6,a.value)!=R::STATE::EXACT||R::make(false,1,15,b.value)!=R::STATE::EXACT)return false;
 D::Context c{7,8,9,D::Kind::JEWLA,D::Policy::AUTO};
 J::Q<1> out{};P::Evidence<1> e{};
 if(P::jewel_sum(c,a,b,out,e)!=S::PASS||!J::equal(out,false,7,30)||!e.published)return false;
 c.policy=D::Policy::INDUCE_JIE;
 if(P::jewel_sum(c,a,b,out,e)!=S::PASS||e.route.route!=D::Route::JIE_WIDE)return false;
 b.unit=4;if(P::jewel_sum(c,a,b,out,e)!=S::REJECTED||e.published||!J::equal(out,false,7,30))return false;
 b.unit=3;c.kind=D::Kind::LONGA;J::LONGA<1> l{};l.unit=3;
 J::TINGZ t{};t.budget={B::UNIT::LOGICAL_TING,1,0,1,0};
 if(P::append(c,l,a,t,l,t,e)!=S::PASS||l.count!=1||t.time.femtoseconds!=10)return false;
 ++c.ticket;auto j=b;j.source=7;
 if(P::append(c,l,j,t,l,t,e)!=S::HOLD||e.published||l.count!=1||t.time.femtoseconds!=10)return false;
 c.kind=D::Kind::QUICKDRAW;c.ticket=9;c.policy=D::Policy::AUTO;
 if(R::make(true,4294967295ULL,1,a.value)!=R::STATE::EXACT||
 R::make(false,4294967295ULL,1,b.value)!=R::STATE::EXACT||
 R::make(false,2,1,w.value)!=R::STATE::EXACT)return false;
 if(P::fused(c,a,b,w,4,out,e)!=S::PASS||!J::equal(out,false,4294967295ULL,1)||e.route.route!=D::Route::DAGGER)return false;
 c.policy=D::Policy::INDUCE_JIE;
 if(P::fused(c,a,b,w,4,out,e)!=S::PASS||!J::equal(out,false,4294967295ULL,1)||e.route.route!=D::Route::JIE_WIDE)return false;
 return P::fused(c,a,b,w,5,out,e)==S::REJECTED&&J::equal(out,false,4294967295ULL,1);
}
constexpr bool geometry(){
 D::Context c{7,8,9,D::Kind::ZED,D::Policy::AUTO};
 milletstoned::Point p{};P::ZedEvidence z{};
 if(P::zed(c,{1,2},{-3,-4},p,z)!=S::PASS||p.x!=-4||p.y!=-6)return false;
 c.kind=D::Kind::VECTORLONGA;
 P::V::Operand a{7,8,9,{{{1,2,3}},2}},b{10,8,9,{{{4,5,6}},3}};
 P::Ratio dot{};P::W::Cross cross{};P::VectorEvidence e{};
 if(P::vector(c,a,b,dot,cross,e)!=S::PASS||!P::A::same(dot,{16,3})||!P::A::same(cross.axis[1],{1,1}))return false;
 c.policy=D::Policy::INDUCE_JIE;
 if(P::vector(c,a,b,dot,cross,e)!=S::PASS||cross.routes.jie!=9)return false;
 b.frame++;return P::vector(c,a,b,dot,cross,e)==S::REJECTED&&P::A::same(dot,{16,3});
}
static_assert(typed());static_assert(geometry());
int main(){return typed()&&geometry()?0:1;}
