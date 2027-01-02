// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_TYEAR_R37.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace A=GLONASS::BIOFIZZ::TYEAR_R37;namespace T=A::T;namespace R=A::R;namespace J=A::J;namespace B=A::B;
constexpr bool fixtures(){
 using S=T::Status;using O=T::Op;
 T::Ratio q[]={ {1,2},{-1,3},{5,6} },v{};A::Cleared c{};
 if(A::clear(q,3,c)!=S::PASS||c.scale!=6||c.coefficient[0]!=3||c.coefficient[1]!=-2||c.coefficient[2]!=5)return false;
 if(A::eval(c,{2,1},v)!=S::PASS||v.n!=19||v.d!=6)return false;
 q[0].d=0;if(A::clear(q,3,c)!=S::REJECTED||c.scale!=6)return false;
 R::RATIONAL<3> x{},y{},z{};A::Route route{};
 if(R::make(false,1,6,x)!=R::STATE::EXACT||R::make(false,1,15,y)!=R::STATE::EXACT||
 A::eval(O::ADD,x,y,z,route)!=S::PASS||route!=A::Route::FAST_EXACT||!J::equal(z,false,7,30))return false;
 if(R::make(false,~0ULL,1,x)!=R::STATE::EXACT||R::make(false,1,1,y)!=R::STATE::EXACT||
 A::eval(O::ADD,x,y,z,route)!=S::PASS||route!=A::Route::WIDE_EXACT||z.numerator.limb[0]||z.numerator.limb[1]||z.numerator.limb[2]!=1)return false;
 A::Coordinates p{};if(A::admit({1,2,3},p)!=S::PASS||p.axis[2].n!=3)return false;
 milletstoned::Point d{};if(A::zed_displacement({1,2},{-3,-4},d)!=S::PASS||d.x!=-4||d.y!=-6)return false;
 J::LONGA<2> l{};l.unit=7;J::JEWEL<2> j{};j.record=1;j.source=2;j.unit=7;
 J::TINGZ t{};t.budget={B::UNIT::LOGICAL_TING,2,0,2,0};J::RECEIPT<2> r{};
 if(R::make(false,1,6,j.value)!=R::STATE::EXACT||A::append(l,j,t,l,t,r,route)!=R::STATE::EXACT||
 l.count!=1||r.input.source!=2||!J::equal(l.value,false,1,6))return false;
 j.unit=8;if(A::append(l,j,t,l,t,r,route)!=R::STATE::UNDEFINED||l.count!=1)return false;
 return true;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
