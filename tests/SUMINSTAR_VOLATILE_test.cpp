// SPDX-License-Identifier: 0BSD
#include "../shared/SUMINSTAR_VOLATILE.hpp"
namespace S=GLONASS::SUMINSTAR;
namespace R=S::REGULAR;
namespace V=S::VOLATILE;
constexpr bool fixture(){
 R::MACHINE m{};
 const R::TERM t[]={{R::OP::ATOM,2,0},{R::OP::ATOM,4,0},{R::OP::REPEAT,0,1}};
 if(!R::compile(t,3,m))return false;
 V::MEMORY<2> v;
 if(!v.configure(m)||v.configure(m))return false;
 S::ROW a{{9,7,6,10,17},1,1,1,-500,-490,1,true};
 S::ROW b{{8,7,6,10,18},1,1,2,0,0,0,false};
 V::HANDLE x{},y{},z{};
 if(v.admit(a,{3,4,5},x)!=V::STATUS::READY||
 v.admit(b,{6,7,8},y)!=V::STATUS::READY)return false;
 auto c=b;c.core.address=19;
 if(v.admit(c,{0,0,0},z)!=V::STATUS::FULL)return false;
 using M=V::MEMORY<2>;
 if(!v.cross_reference(x,y,{9,8,6,M::RELATION::FAMILY})||
 !v.cross_reference(x,y,{9,8,6,M::RELATION::FRIEND})||
 v.cross_reference(x,y,{9,7,6,M::RELATION::FAMILY}))return false;
 V::F::POINT p{};S::U q{},zq{};
 if(v.witness(x,p,q,zq)!=V::STATUS::READY||p.x!=3||p.y!=4||p.z!=5||q!=1||zq!=4)return false;
 const unsigned data[]={2,1,1,0,1};
 R::RESULT r{};
 for(unsigned i=0;i<5;++i){
  if(v.push(x,{10+i,data[i]},r)!=V::STATUS::READY||r!=R::recognize(m,data,i+1))return false;
 }
 if(v.push(x,{14,1},r)!=V::STATUS::INVALID||v.push(x,{15,16},r)!=V::STATUS::INVALID)return false;
 if(v.push(y,{10,2},r)!=V::STATUS::READY||r!=R::RESULT::MATCH)return false;
 if(v.release(x)!=V::STATUS::READY||v.read(x,a)!=V::STATUS::STALE||
 v.admit(c,{0,0,0},z)!=V::STATUS::READY||z.slot!=x.slot||z.generation==x.generation||
 v.read(x,a)!=V::STATUS::STALE||v.read(z,a)!=V::STATUS::READY||!S::equal(a,c))return false;
 return v.push(z,{10,2},r)==V::STATUS::READY&&r==R::RESULT::MATCH;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
