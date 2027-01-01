// SPDX-License-Identifier: 0BSD
#pragma once
namespace PRINTEXAS::FART_WIDTHS {
static_assert(sizeof(unsigned char)==1 && static_cast<unsigned char>(256)==0);
using U=unsigned long long;
enum class WIDTH:unsigned { FART8=8,FART16=16,FART24=24,FART32=32,FART64=64,FART128=128 };
constexpr unsigned lane_bits(WIDTH w) noexcept {
 switch(w){case WIDTH::FART8:return 2;case WIDTH::FART16:return 4;
 case WIDTH::FART24:return 6;case WIDTH::FART32:return 8;
 case WIDTH::FART64:return 16;case WIDTH::FART128:return 32;default:return 0;}
}
struct CHANNELS { U torque{},mirage{},cyan{},marine{}; };
struct WORD { WIDTH width{}; unsigned char bytes[16]{}; };
constexpr bool pack(WIDTH w,CHANNELS v,WORD& out) noexcept {
 const unsigned n=lane_bits(w);if(!n)return false;
 const U values[4]={v.torque,v.mirage,v.cyan,v.marine};
 WORD candidate{};candidate.width=w;
 for(unsigned i=0;i<4;++i){
  if(values[i]>((U{1}<<n)-1))return false;
  for(unsigned b=0;b<n;++b){
   const unsigned pos=i*n+b;
   if((values[i]>>(n-1-b))&1)
    candidate.bytes[pos/8]|=static_cast<unsigned char>(1u<<(7-pos%8));
  }
 }
 out=candidate;return true;
}
constexpr bool unpack(const WORD& in,CHANNELS& out) noexcept {
 const unsigned n=lane_bits(in.width);if(!n)return false;
 for(unsigned i=n/2;i<16;++i)if(in.bytes[i])return false;
 U v[4]{};
 for(unsigned i=0;i<4;++i)for(unsigned b=0;b<n;++b){
  const unsigned pos=i*n+b;v[i]=(v[i]<<1)|((in.bytes[pos/8]>>(7-pos%8))&1u);
 }
 out={v[0],v[1],v[2],v[3]};return true;
}
inline constexpr unsigned MAX_BATCH=128;
// One explicitly created batch; no implicit reset or rollover.
class BATCH {
 WORD records_[MAX_BATCH]{};unsigned count_{};
public:
 constexpr unsigned count()const noexcept{return count_;}
 constexpr bool append(WIDTH w,CHANNELS v) noexcept {
  if(count_==MAX_BATCH)return false;
  WORD candidate{};if(!pack(w,v,candidate))return false;
  records_[count_++]=candidate;return true;
 }
 constexpr bool read(unsigned i,WORD& out)const noexcept {
  if(i>=count_)return false;out=records_[i];return true;
 }
};
}
