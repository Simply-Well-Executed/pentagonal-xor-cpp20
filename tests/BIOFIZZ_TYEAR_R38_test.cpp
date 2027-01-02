// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_TYEAR_R38.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace A=GLONASS::BIOFIZZ::TYEAR_R38;namespace R=A::R;namespace T=R::T;namespace B=R::B;namespace D=R::D;namespace S=A::S;
constexpr bool sapphire(){
 S::L::Gate g{};S::L::Bus b{},out{};
 if(!S::L::encode_gate({S::fixture_region,0},g)||!S::L::encode_bus({S::fixture_region,0},b))return false;
 for(unsigned i=0;i<=33;++i){
  const auto actual=A::sapphire_prove(g,b,i),want=S::prove(g.data(),32,b.data(),32,i);
  if(actual.state!=want.state||actual.checked!=want.checked)return false;
 }
 const auto keep=out;
 if(A::sapphire_step(g,b,0,out)!=S::Status::HOLD||!S::C::equal(out,keep))return false;
 if(A::sapphire_step(g,b,1,out)!=S::Status::PASS)return false;
 auto bad=b;bad[0]^=1;
 return A::sapphire_prove(g,bad,32).state==S::State::REJECTED;
}
static_assert(sapphire());
int main(){
 using V=R::Result;
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return 1;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,-1)!=V::PASS)return 2;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 T::Request q{};q.family[0]={3,1,3};q.family[1]={0,2,2};q.family[2]={0,5,3};
 q.count=63;for(unsigned i=0;i<63;++i)q.third[i]={7,i+1,static_cast<R::I>(i)-31};
 const R::Frame f{7,10,20,{0,0,0}};
 for(unsigned reverse=0;reverse<2;++reverse){
  R::Candidate c{};if(R::propose(m,s,q,f,reverse!=0,c)!=V::PASS)return 3;
  R::Receipt r{};
  for(unsigned i=0;i<=63;++i){
   if(A::topaz_verify(m,s,q,f,c,i,true,r)!=(i==63?V::PASS:V::HOLD)||r.checked!=i||r.exit_authorized!=(i==63))return 4;
  }
  c.node[reverse?62:0].xyz2.n++;
  if(A::numeric(c.node[reverse?62:0])!=A::Status::REJECTED||A::topaz_verify(m,s,q,f,c,63,true,r)!=V::REJECTED)return 5;
 }
 return sapphire()?0:6;
}
