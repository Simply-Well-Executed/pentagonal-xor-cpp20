// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_SIDECHANNEL.hpp"
namespace A=GLONASS::RADIANT::SIDECHANNEL;
namespace SC=A::SC;
namespace C=GLONASS::RADIANT::CALCI;
namespace M=A::M;
constexpr C::Exact rat(unsigned n,unsigned d=1) noexcept {
 C::Exact x{};x.numerator.limb[0]=n;x.denominator.limb[0]=d;return x;
}
bool timing() noexcept {
 const unsigned rates[]={1,30,60,144,10000};
 for(auto h:rates){
  SC::Q q{1,2,9,3,4,h};
  for(unsigned n=0;n<100;++n){
   A::Window w{};A::U tick=99;
   if(!A::window(q,q,3*n+1,w)||w.main!=3*n+1||w.syn!=3*n+2||
      w.ack!=3*n+3||w.deadline!=3*n+4||
      !C::J::equal(w.duration.value,false,1,3*h))return false;
   if(A::logical_tick(q,{rat(n,3*h)},tick)!=A::State::EXACT||tick!=n)return false;
   if(A::logical_tick(q,{rat(2*n+1,6*h)},tick)!=A::State::EXACT||tick!=n)return false;
  }
 }
 SC::Q q{1,2,9,3,4,60},wrong=q;++wrong.agreement;
 A::Window w{};w.main=99;
 return !A::window(q,wrong,1,w)&&!A::window(q,q,2,w)&&
 !A::window(q,q,~A::U{0}-2,w)&&w.main==99;
}
bool lifecycle() noexcept {
 SC::Q q{1,2,9,3,4,60};SC::F::ID id{1,2,9,1,2,1};
 SC::F::H::PAGE base{},target{},out{};target.word[0]=7;
 SC::F::FRAME frame{};if(!SC::F::encode(id,base,target,frame))return false;
 SC::REQUEST r{q,id,7,2};SC::CHANNEL c;A::U rev{};
 SC::E::D::CLAIM claims[5]{};
 for(unsigned i=0;i<5;++i)claims[i]={static_cast<SC::E::D::GATE>(i),id,7,i+1,SC::E::D::STATE::ACCEPTED};
 if(c.syn(r,frame,true)||!c.establish(q,q,1,1,base,true)||!c.syn(r,frame,true)||
 c.syn_ack(r,6,claims,1,2,65,target)||c.main_update(q,4,2,target,true,false)||
 !c.main_snapshot(out)||!SC::F::H::equal(out,base)||c.clean_snapshot(out,rev))return false;
 // Explicit externally witnessed abandonment; no late acknowledgement.
 if(!c.main_update(q,4,2,base,true,true)||c.syn_ack(r,3,claims,1,2,65,target)||
 c.syn(r,frame,true)||c.clean_snapshot(out,rev))return false;
 SC::F::ID next{1,2,9,2,3,2};SC::REQUEST fresh{q,next,8,5};
 if(!SC::F::encode(next,base,target,frame)||!c.syn(fresh,frame,true))return false;
 for(unsigned i=0;i<5;++i)claims[i]={static_cast<SC::E::D::GATE>(i),next,8,i+1,SC::E::D::STATE::ACCEPTED};
 if(!c.syn_ack(fresh,6,claims,1,2,65,target)||!c.clean_snapshot(out,rev)||rev!=3||
 !SC::F::H::equal(out,target)||!c.main_snapshot(out)||!SC::F::H::equal(out,base))return false;
 return !c.syn_ack(fresh,6,claims,1,2,65,target)&&
 !c.main_update(q,7,3,target,false,true)&&c.main_update(q,7,3,target,true,true)&&
 c.main_snapshot(out)&&SC::F::H::equal(out,target);
}
bool comparison() noexcept {
 M::Plan p{};p.epoch=1;p.block=2;p.rate={{rat(100)}};p.slot[0]={1,2,3};
 M::Channel channel{0,p.slot[0],{{rat(4)},{rat(0)}}};
 M::Composite x{};M::S::Block oracle{};oracle.value[0]=channel.symbol;bool same=false;
 if(M::encode(p,&channel,1,x)!=A::State::EXACT||
 A::compare(p,x,oracle,same)!=A::State::EXACT||!same)return false;
 // Alter occupied DC only: structural decode accepts, oracle differs.
 for(auto& s:x.samples.value)s.i.amplitude=rat(2);
 return A::compare(p,x,oracle,same)==A::State::EXACT&&!same;
}
int main(){if(!timing())return 1;if(!SC::regression())return 2;if(!lifecycle())return 3;if(!comparison())return 4;return 0;}
