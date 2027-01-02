// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::UNICORN::OC7 {
using U=unsigned long long;
inline constexpr U BITS_SEC=362880000ULL,BYTES_SEC=BITS_SEC/8,
 GRID=300,PER_BEAT=BYTES_SEC/GRID,LOCAL_BASE=300000000,LOCAL_TARGET=1000000000;
static_assert(BYTES_SEC==45360000&&PER_BEAT==151200&&BYTES_SEC%GRID==0);
// Logical beat credit capped at one second; allows bursts up to that cap.
// Caller supplies elapsed beats; actual time and wire overhead unverified.
class CREDIT {
 U beat_{},credit_{};
public:
 constexpr bool advance(U beat) noexcept {
  if(beat<=beat_)return false;
  U delta=beat-beat_;
  U earned=delta>=GRID?BYTES_SEC:delta*PER_BEAT;
  credit_=earned>BYTES_SEC-credit_?BYTES_SEC:credit_+earned;beat_=beat;return true;
 }
 constexpr bool spend(U payload,U overhead) noexcept {
  if(!payload||payload>credit_||overhead>credit_-payload)return false;
  credit_-=payload+overhead;return true;
 }
 constexpr U available() const noexcept{return credit_;}
};
constexpr bool regression() noexcept {
 CREDIT c;return !c.spend(1,0)&&c.advance(1)&&c.available()==151200&&
 !c.spend(151200,1)&&c.spend(4096,36)&&!c.advance(1)&&
 c.advance(301)&&c.available()==BYTES_SEC;
}
static_assert(regression());
inline constexpr bool PHYSICAL_TRANSPORT=false,RELEASE_HOLD=true;
}
