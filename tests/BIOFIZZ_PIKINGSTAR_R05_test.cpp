// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PIKINGSTAR_R05.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace P=GLONASS::BIOFIZZ::PIKINGSTAR_R05;namespace D=P::D;namespace R=P::R;namespace T=P::T;
using S=T::Status;using O=T::Op;
constexpr bool wide(){
 D::Context c{7,8,9,D::Kind::QUICKDRAW,D::Policy::AUTO};
 T::Program p{};p.count=3;p.inputs=2;p.node[0]={O::INPUT,0,0,{}};p.node[1]={O::INPUT,1,0,{}};p.node[2]={O::ADD,0,1,{}};
 R::RATIONAL<3> in[2]{},out{};P::Tape<3> e{};
 if(R::make(false,~0ULL,1,in[0])!=R::STATE::EXACT||R::make(false,1,1,in[1])!=R::STATE::EXACT)return false;
 if(P::eval(c,p,in,2,out,e)!=S::PASS||out.numerator.limb[2]!=1||out.numerator.limb[0]||
 e.jie!=1||e.attempted!=3||!e.published)return false;
 p.node[2].op=O::DIV;in[1]={};
 return P::eval(c,p,in,2,out,e)==S::REJECTED&&out.numerator.limb[2]==1&&e.rejected==1&&!e.published;
}
constexpr bool precision(){
 P::DecimalEvidence d{};T::Ratio v{};
 if(P::decimal({-125,3},v,d)!=S::PASS||v.n!=-1||v.d!=8)return false;
 if(P::decimal({1,19},v,d)!=S::REJECTED||v.n!=-1)return false;
 P::Q62Evidence q{};T::I raw{};const auto half=static_cast<T::I>(P::scale/2);
 if(P::q62(O::MUL,1,half,raw,q)!=S::PASS||raw!=1)return false;
 if(P::q62(O::MUL,3,half,raw,q)!=S::PASS||raw!=1)return false;
 if(P::q62(O::MUL,-3,half,raw,q)!=S::PASS||raw!=-1)return false;
 if(P::q62(O::ADD,static_cast<T::I>(P::raw_limit),1,raw,q)!=S::HOLD||raw!=-1)return false;
 if(P::q62(O::DIV,1,0,raw,q)!=S::REJECTED||raw!=-1)return false;
 P::Interval a{1,3,10},b{-2,4,10},z{};P::IntervalEvidence e{};
 if(P::interval(O::SUB,a,b,z,e)!=S::PASS||z.lo!=-3||z.hi!=5||z.denominator!=10)return false;
 return P::interval(O::MUL,a,b,z,e)==S::REJECTED&&z.hi==5;
}
static_assert(wide());static_assert(precision());
int main(){
 if(!wide()||!precision())return 1;
 for(T::I i=-8;i<=8;++i)for(T::I j=-8;j<=8;++j)for(unsigned op=2;op<=5;++op){
  const T::I a=i*static_cast<T::I>(P::scale/8),b=j*static_cast<T::I>(P::scale/8);
  T::I out{};P::Q62Evidence e{};P::q62(static_cast<O>(op),a,b,out,e);
  if(e.execution!=e.oracle||(e.execution==S::PASS&&(!e.published||e.candidate!=e.reference_value)))return 2;
 }
 return 0;
}
