// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PIKINGSTAR_ALI_R03.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace Q=GLONASS::BIOFIZZ::PIKINGSTAR_R03;namespace X=GLONASS::BIOFIZZ::PIKINGSTAR_ALI_R03;
namespace D=Q::D;namespace T=Q::T;using S=T::Status;using O=T::Op;
constexpr bool tape(){
 D::Context c{7,8,9,D::Kind::QUICKDRAW,D::Policy::AUTO};
 Q::W::Quickdraw out{};Q::QuickdrawEvidence e{};
 if(Q::quickdraw(c,{5,1},out,e)!=S::PASS||!Q::A::same(out.value,{30,1})||
 out.routes.dagger!=6||e.tape.attempted!=8||!Q::audit(e.tape))return false;
 c.policy=D::Policy::INDUCE_JIE;
 if(Q::quickdraw(c,{5,1},out,e)!=S::PASS||out.routes.jie!=6||!Q::audit(e.tape))return false;
 e.tape.node[3].candidate.n++;if(Q::audit(e.tape))return false;
 T::Program p{};p.count=4;p.node[0]={O::LITERAL,0,0,{1,1}};p.node[1]={O::LITERAL,0,0,{0,1}};
 p.node[2]={O::DIV,0,1,{}};p.node[3]={O::ADD,0,0,{}};
 T::Ratio v{77,1};Q::TapeEvidence r{};
 if(Q::eval(c,p,nullptr,0,v,r)!=S::REJECTED||r.attempted!=3||r.passed!=2||
 r.rejected!=1||r.node[3].attempted||r.published||!Q::A::same(v,{77,1})||!Q::audit(r))return false;
 p.node[2].a=2;return Q::eval(c,p,nullptr,0,v,r)==S::REJECTED&&!r.topology_admitted&&r.attempted==0;
}
constexpr bool integrals(){
 T::Ratio v[5]{};
 if(X::integral_reference({0,1},{1,2},v)!=S::PASS||!Q::A::same(v[0],{4,5})||
 !Q::A::same(v[1],{2,5})||!Q::A::same(v[2],{16,9})||
 !Q::A::same(v[3],{-4,5})||!Q::A::same(v[4],{-2,5}))return false;
 if(X::integral_reference({1,2},{0,1},v)!=S::PASS||!Q::A::same(v[0],{-4,5}))return false;
 return X::integral_reference({1,1},{0,1},v)==S::REJECTED&&Q::A::same(v[0],{-4,5});
}
static_assert(tape());static_assert(integrals());
int main(){
 if(!tape()||!integrals())return 1;
 for(T::I a=-7;a<=7;++a)for(T::I b=-7;b<=7;++b){
  X::A::Integral old{};T::Ratio v[5]{};
  if(X::A::integrate({a,8},{b,8},old)!=X::A::Status::PASS||X::integral_reference({a,8},{b,8},v)!=S::PASS)return 2;
  const X::A::Ratio w[]={old.cosine,old.sine,old.tan_second,old.cos_second,old.sin_second};
  for(unsigned i=0;i<5;++i)if(!Q::A::same(v[i],{w[i].n,w[i].d}))return 3;
 }
 return 0;
}
