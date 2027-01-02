// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_PENTIBIT.hpp"
#include "../shared/GLONASS/GLONASS_UNICORN_PENTIBIT_AUTH.hpp"
namespace P=GLONASS::RADIANT::PENTIBIT;
namespace M=P::M;
namespace F=P::F;
namespace A=GLONASS::UNICORN::PENTIBIT_AUTH;
namespace C=GLONASS::RADIANT::CALCI;
constexpr C::Exact rat(unsigned n,unsigned d=1) noexcept {
 C::Exact x{};x.numerator.limb[0]=n;x.denominator.limb[0]=d;return x;
}
bool oracle() noexcept {
 for(unsigned mask=0;mask<16;++mask){
  M::Plan p{};p.epoch=7;p.block=8;p.rate={{rat(200,2)}};
  M::Channel channels[4]{};unsigned count=0;
  for(unsigned k=0;k<4;++k)if(mask&(1u<<k)){
   p.slot[k]={k+1,k+11,k+21};
   channels[count++]={k,p.slot[k],{{rat(0)},{rat(0)}}};
  }
  M::Composite x{},y{};P::Page page{},again{},base{};F::FRAME f{};
  F::ID id{1,2,9,1,2,3};
  if(M::encode(p,channels,count,x)!=C::State::EXACT||!P::serialize(x,page))return false;
  P::Page expected{};expected.word[0]=0x52414449414E5401ULL;
  expected.word[1]=7;expected.word[2]=8;expected.word[4]=100;expected.word[5]=1;
  for(unsigned k=0;k<4;++k){
   if(mask&(1u<<k)){expected.word[6+3*k]=k+1;expected.word[7+3*k]=k+11;expected.word[8+3*k]=k+21;}
   expected.word[20+6*k]=1;expected.word[23+6*k]=1;
  }
  if(!F::H::equal(page,expected)||!P::frame(id,base,x,f)||
     !P::reconstruct(id,base,f,p,y)||!P::serialize(y,again)||!F::H::equal(page,again))return false;
 }
 return true;
}
bool rejects() noexcept {
 M::Plan p{};p.epoch=7;p.block=8;p.rate={{rat(100)}};p.slot[0]={1,11,21};
 M::Channel c{0,p.slot[0],{{rat(4)},{rat(0)}}};
 M::Composite x{},out{};P::Page page{},base{};
 if(M::encode(p,&c,1,x)!=C::State::EXACT||!P::serialize(x,page))return false;
 out.plan.epoch=99;
 for(unsigned k=42;k<512;++k){
  auto bad=page;bad.word[k]=1;
  if(P::deserialize(bad,p,out)||out.plan.epoch!=99)return false;
 }
 auto bad=page;bad.word[4]=200;bad.word[5]=2;
 if(P::deserialize(bad,p,out))return false;
 bad=page;bad.word[18]=1;bad.word[19]=0;
 if(P::deserialize(bad,p,out))return false;
 bad=page;bad.word[20]=0;if(P::deserialize(bad,p,out))return false;
 F::ID id{1,2,9,1,2,3};F::FRAME f{};
 if(!P::frame(id,base,x,f))return false;
 auto wrong=id;++wrong.sequence;
 if(P::reconstruct(wrong,base,f,p,out))return false;
 --f.size;if(P::reconstruct(id,base,f,p,out))return false;
 return out.plan.epoch==99;
}
int main(){
 if(!oracle())return 1;
 if(!rejects())return 2;
 if(!F::regression())return 3;
 if(!A::regression())return 4;
 return 0;
}
