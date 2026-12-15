// SPDX-License-Identifier: 0BSD
#include "../shared/SUMINSTAR_VOLATILE.hpp"
namespace S=GLONASS::SUMINSTAR;
namespace R=S::REGULAR;
namespace I=R::INSPO;
namespace V=S::VOLATILE;
// Independent queue traversal; no production closure or bit decoder.
constexpr R::U oracle(const R::MACHINE& m,R::U seed) noexcept {
 bool seen[64]{};unsigned queue[64]{},head=0,tail=0;
 for(unsigned i=0;i<m.n;++i)if(seed&(1ULL<<i)){seen[i]=true;queue[tail++]=i;}
 while(head<tail){
  unsigned p=queue[head++];
  for(unsigned j=0;j<m.n;++j)if(!seen[j]&&(m.eps[p]&(1ULL<<j))){
   seen[j]=true;queue[tail++]=j;
  }
 }
 R::U result=0;for(unsigned i=0;i<m.n;++i)if(seen[i])result|=1ULL<<i;
 return result;
}
constexpr R::U transition(const R::MACHINE& m,R::U in,unsigned c) noexcept {
 R::U next=0;for(unsigned i=0;i<m.n;++i)if(in&(1ULL<<i))next|=m.step[i][c];
 return oracle(m,next);
}
constexpr bool paths_fixture(){
 // Exhaust every directed 3-node epsilon graph, including self loops.
 for(unsigned g=0;g<512;++g){
  R::MACHINE m{};m.n=3;m.start=0;m.finish=2;m.ready=true;
  for(unsigned i=0;i<3;++i)m.eps[i]=(g>>(3*i))&7;
  I::PATHS p{};if(!I::paths(m,p)||p.n!=3)return false;
  for(unsigned i=0;i<3;++i)if(p.row[i].bits!=oracle(m,1ULL<<i))return false;
 }
 return true;
}
constexpr bool boundary_fixture(){
 R::MACHINE m{};m.n=64;m.start=0;m.finish=63;m.ready=true;
 for(unsigned i=0;i<64;++i){
  for(unsigned c=0;c<16;++c)m.step[i][c]=1ULL<<((i+c)%64);
 }
 I::PLAN p;if(!p.configure(m)||p.configure(m))return false;
 for(unsigned i=0;i<64;++i)for(unsigned c=0;c<16;++c){
  I::SET out{};if(!p.advance({1ULL<<i},I::SYMBOL(c),out)||out.bits!=(1ULL<<((i+c)%64)))return false;
 }
 for(unsigned c=0;c<16;++c){
  I::SET out{};if(!p.advance({~0ULL},I::SYMBOL(c),out)||out.bits!=~0ULL)return false;
  if(!p.advance({0},I::SYMBOL(c),out)||out.bits)return false;
 }
 I::SET guard{123};if(p.advance({1},I::SYMBOL(16),guard)||guard.bits!=123)return false;
 if(p.result({1ULL<<63})!=R::RESULT::MATCH||p.result({0})!=R::RESULT::NO_MATCH)return false;
 I::VEC9A lanes{},out{};
 for(unsigned i=0;i<9;++i)lanes.lane[i].bits=1ULL<<(7*i);
 if(!p.advance(lanes,I::SYMBOL(15),out))return false;
 for(unsigned i=0;i<9;++i)if(out.lane[i].bits!=(1ULL<<((7*i+15)%64)))return false;
 // In-place aliasing must also preserve the staged result.
 if(!p.advance(lanes,I::SYMBOL(15),lanes))return false;
 for(unsigned i=0;i<9;++i)if(lanes.lane[i].bits!=out.lane[i].bits)return false;
 return true;
}
constexpr bool reject_fixture(){
 R::MACHINE m{};m.n=3;m.start=0;m.finish=2;m.ready=true;
 I::PLAN p;I::SET out{99};
 if(p.advance({1},I::SYMBOL(0),out)||out.bits!=99||p.result({1})!=R::RESULT::HOLD)return false;
 I::PATHS paths{};paths.n=42;
 m.eps[0]=8;
 if(I::paths(m,paths)||paths.n!=42||p.configure(m))return false;
 m.eps[0]=0;if(!p.configure(m))return false;
 if(p.advance({8},I::SYMBOL(0),out)||out.bits!=99||p.result({8})!=R::RESULT::HOLD)return false;
 I::VEC9A a{},b{};a.lane[8].bits=8;
 for(auto& lane:b.lane)lane.bits=7;
 if(p.advance(a,I::SYMBOL(0),b))return false;
 for(auto lane:b.lane)if(lane.bits!=7)return false;
 return !I::valid(I::STATE_ID(3),3)&&I::valid(I::STATE_ID(2),3);
}
constexpr bool equivalence(){
 const R::TERM patterns[3][3]={
 {{R::OP::ATOM,2,0},{R::OP::ATOM,4,0},{R::OP::UNION,0,1}},
 {{R::OP::ATOM,2,0},{R::OP::ATOM,4,0},{R::OP::PRODUCT,0,1}},
 {{R::OP::ATOM,2,0},{R::OP::ATOM,4,0},{R::OP::REPEAT,0,1}}};
 for(const auto& t:patterns){
  R::MACHINE m{};if(!R::compile(t,3,m))return false;
  I::PLAN p;if(!p.configure(m)||p.seed().bits!=oracle(m,1ULL<<m.start))return false;
  for(unsigned len=1,power=3;len<=5;++len,power*=3)
   for(unsigned word=0;word<power;++word){
    unsigned data[5]{},v=word;auto state=p.seed();
    for(unsigned i=0;i<len;++i){
     data[i]=v%3;v/=3;I::SET next{};
     if(!p.advance(state,I::SYMBOL(data[i]),next)||next.bits!=transition(m,state.bits,data[i]))return false;
     state=next;
    }
    if(p.result(state)!=R::recognize(m,data,len))return false;
   }
 }
 return true;
}
constexpr bool batch_fixture(){
 R::MACHINE m{};const R::TERM t[]={{R::OP::ATOM,2,0},{R::OP::ATOM,4,0},{R::OP::REPEAT,0,1}};
 if(!R::compile(t,3,m))return false;
 V::MEMORY<9> mem;if(!mem.configure(m))return false;
 V::HANDLE h[9]{};V::EVENT e[9]{};R::RESULT out[9]{};
 for(unsigned i=0;i<9;++i){
  S::ROW row{{i+1,1,1,10,i},1,1,i+1,0,0,0,false};
  if(mem.admit(row,{static_cast<long long>(i),0,0},h[i])!=V::STATUS::READY)return false;
  e[i]={10,2};out[i]=R::RESULT::HOLD;
 }
 // Late invalid symbol must not consume any earlier lane or alter outputs.
 e[8].symbol=16;if(mem.push9(h,e,out)!=V::STATUS::INVALID)return false;
 for(auto r:out)if(r!=R::RESULT::HOLD)return false;
 e[8].symbol=2;
 const auto saved=h[8];h[8]=h[0];
 if(mem.push9(h,e,out)!=V::STATUS::INVALID)return false;
 for(auto r:out)if(r!=R::RESULT::HOLD)return false;
 h[8]=saved;
 if(mem.push9(h,e,out)!=V::STATUS::READY)return false;
 for(auto r:out)if(r!=R::RESULT::MATCH)return false;
 // Distinct events yield distinct lane outcomes.
 for(unsigned i=0;i<9;++i){e[i]={11,i%2?0u:1u};out[i]=R::RESULT::HOLD;}
 e[8].tick=10;if(mem.push9(h,e,out)!=V::STATUS::INVALID)return false;
 for(auto r:out)if(r!=R::RESULT::HOLD)return false;
 e[8].tick=11;
 if(mem.push9(h,e,out)!=V::STATUS::READY)return false;
 for(unsigned i=0;i<9;++i)if(out[i]!=(i%2?R::RESULT::NO_MATCH:R::RESULT::MATCH))return false;
 if(mem.release(h[8])!=V::STATUS::READY)return false;
 for(unsigned i=0;i<9;++i){e[i]={12,1};out[i]=R::RESULT::HOLD;}
 if(mem.push9(h,e,out)!=V::STATUS::STALE)return false;
 for(auto r:out)if(r!=R::RESULT::HOLD)return false;
 R::RESULT r{};return mem.push(h[0],{12,1},r)==V::STATUS::READY&&r==R::RESULT::MATCH;
}
static_assert(reject_fixture());
static_assert(batch_fixture());
// Exhaustive sweeps run at runtime to bound constexpr build cost.
int main(){
 if(!paths_fixture())return 1;
 if(!boundary_fixture())return 2;
 if(!reject_fixture())return 3;
 if(!equivalence())return 4;
 if(!batch_fixture())return 5;
 return 0;
}
