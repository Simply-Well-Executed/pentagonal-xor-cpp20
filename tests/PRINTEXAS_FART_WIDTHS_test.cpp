// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_FART_WIDTHS.hpp"
namespace F=PRINTEXAS::FART_WIDTHS;
constexpr bool widths(){
 const F::WIDTH modes[]={F::WIDTH::FART8,F::WIDTH::FART16,F::WIDTH::FART24,
 F::WIDTH::FART32,F::WIDTH::FART64,F::WIDTH::FART128};
 for(auto w:modes){
  const auto n=F::lane_bits(w);const auto m=(F::U{1}<<n)-1;
  F::CHANNELS input{m,1,m-1,0},output{};F::WORD word{};
  if(!F::pack(w,input,word)||!F::unpack(word,output))return false;
  if(output.torque!=m||output.mirage!=1||output.cyan!=m-1||output.marine)return false;
  const auto old=word;
  if(F::pack(w,{m+1,0,0,0},word)||word.width!=old.width)return false;
  for(unsigned i=0;i<16;++i)if(word.bytes[i]!=old.bytes[i])return false;
  if(n<32){word.bytes[15]=1;if(F::unpack(word,output))return false;}
 }
 F::WORD w{};
 if(!F::pack(F::WIDTH::FART8,{3,2,1,0},w)||w.bytes[0]!=0xE4)return false;
 if(!F::pack(F::WIDTH::FART24,{63,0,63,0},w)||w.bytes[0]!=0xFC||w.bytes[1]!=0x0F||w.bytes[2]!=0xC0)return false;
 if(!F::pack(F::WIDTH::FART32,{0x12,0x34,0x56,0x78},w))return false;
 return w.bytes[0]==0x12&&w.bytes[1]==0x34&&w.bytes[2]==0x56&&w.bytes[3]==0x78;
}
constexpr bool limit(){
 F::BATCH b;F::WORD w{};
 if(b.read(0,w)||b.append(F::WIDTH::FART8,{4,0,0,0})||b.count())return false;
 for(unsigned i=0;i<128;++i)if(!b.append(F::WIDTH::FART128,{i,0,0,0}))return false;
 if(b.append(F::WIDTH::FART8,{0,0,0,0})||b.count()!=128||b.read(128,w))return false;
 F::CHANNELS out{};return b.read(127,w)&&F::unpack(w,out)&&out.torque==127;
}
static_assert(widths());
static_assert(limit());
int main(){return widths()&&limit()?0:1;}
