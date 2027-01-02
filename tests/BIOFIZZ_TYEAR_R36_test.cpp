// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_ARRI_XX_R36.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace T=GLONASS::BIOFIZZ::TYEAR;
constexpr bool same(T::Ratio a,T::Ratio b){return a.n==b.n&&a.d==b.d;}
constexpr bool fixtures(){
 using S=T::Status;using O=T::Op;
 T::Witness w{};if(T::QUICKDRAW({5,1},w)!=S::PASS||!same(w.value,{30,1})||!same(w.polynomial,{150,1}))return false;
 if(T::QUICKDRAW({0,1},w)!=S::REJECTED||!same(w.value,{30,1}))return false;
 if(T::QUICKDRAW({-2,1},w)!=S::PASS||!same(w.value,{170,1}))return false;
 T::Ratio v{};if(T::admit(-9223372036854775807LL-1,4,v)!=S::PASS||!same(v,{-2305843009213693952LL,1}))return false;
 if(T::admit_unsigned(~0ULL,v)!=S::HOLD||T::admit(1,0,v)!=S::REJECTED)return false;
 if(T::arithmetic(O::MUL,{T::limit,2},{2,static_cast<T::U>(T::limit)},v)!=S::PASS||!same(v,{1,1}))return false;
 if(T::arithmetic(O::ADD,{T::limit,1},{1,1},v)!=S::HOLD||!same(v,{1,1}))return false;
 T::Program p{};p.count=5;p.inputs=1;p.node[0]={O::LITERAL,0,0,{2,3}};p.node[1]={O::LITERAL,0,0,{1,6}};
 p.node[2]={O::ADD,0,1,{}};p.node[3]={O::INPUT,0,0,{}};p.node[4]={O::MUL,2,3,{}};
 T::Plan plan{};T::Receipt r{};T::Ratio x{6,1};
 if(plan.prepare(p)!=S::PASS||plan.eval(&x,1,v,r)!=S::PASS||!same(v,{5,1})||r.folded!=1||r.runtime_ops!=1)return false;
 p.node[4].a=4;if(plan.prepare(p)!=S::REJECTED)return false;
 x={12,1};if(plan.eval(&x,1,v,r)!=S::PASS||!same(v,{10,1}))return false;
 for(T::I i=-20;i<=20;++i)for(T::I j=1;j<=20;++j){
  if(!i)continue;
  if(T::QUICKDRAW({i,static_cast<T::U>(j)},w)!=S::PASS)return false;
  T::Ratio oracle{};const T::I n=-10*i*i+100*i*j-100*j*j,d=i*j;
  if(T::admit(d<0?-n:n,T::mag(d),oracle)!=S::PASS||!same(oracle,w.value))return false;
 }
 return true;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
