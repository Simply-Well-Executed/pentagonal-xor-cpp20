// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_ZED_GEOMETRY.hpp"
namespace GLONASS::ZED_BLOCK999 {
enum class LEVEL { X,XX,XXX };
enum class SYMBOL { Y,Z,Q,F,R,O,P };
inline constexpr unsigned MAX_X=999,MAX_EVENTS=9;
struct EVENT {unsigned threshold{};SYMBOL symbol{};bool cancelled{};};
struct BLOCK {
 LEVEL level{};unsigned count{},exponent[MAX_X]{};
 EVENT events[MAX_EVENTS]{};unsigned event_count{},active_count{},new_at_888{};
};
constexpr bool append(BLOCK& b,unsigned threshold,SYMBOL s) noexcept {
 if(b.event_count>=MAX_EVENTS)return false;
 b.events[b.event_count++]={threshold,s,false};++b.active_count;return true;
}
// X coordinates remain separate from staged symbolic events.
// Y is admitted strictly after 32; other thresholds are inclusive.
// Z at 64 and Z at 888 retain distinct provenance coordinates.
// R cancellation is symbolic pairing, never erasure of event records.
constexpr bool construct(LEVEL level,unsigned n,BLOCK& out) noexcept {
 if(level==LEVEL::X?(!n||n>9):level==LEVEL::XX?(n<9||n>99):
 level==LEVEL::XXX?(n<99||n>MAX_X):true)return false;
 BLOCK b{};b.level=level;b.count=n;
 for(unsigned i=0;i<n;++i)b.exponent[i]=(!i||i+1==n)?2:1;
 if(n>32&&!append(b,33,SYMBOL::Y))return false;
 if(n>=64&&!append(b,64,SYMBOL::Z))return false;
 if(n>=128&&!append(b,128,SYMBOL::Q))return false;
 if(n>=256&&!append(b,256,SYMBOL::F))return false;
 if(n>=512&&!append(b,512,SYMBOL::R))return false;
 if(n>=888){
  if(!append(b,888,SYMBOL::Z)||!append(b,888,SYMBOL::O)||
     !append(b,888,SYMBOL::R)||!append(b,888,SYMBOL::P))return false;
  // Cancel the R from 512 with the R from 888, retaining both receipts.
  b.events[4].cancelled=true;b.events[7].cancelled=true;
  b.active_count-=2;b.new_at_888=3;
 }
 out=b;return true;
}
constexpr unsigned exponent_sum(const BLOCK& b) noexcept {
 if(!b.count||b.count>MAX_X)return 0;
 unsigned sum=0;for(unsigned i=0;i<b.count;++i)sum+=b.exponent[i];return sum;
}
inline bool regression() noexcept {
 bool ok=true;BLOCK b{};
 for(unsigned n=1;n<=MAX_X;++n){
  LEVEL l=n<=9?LEVEL::X:n<=99?LEVEL::XX:LEVEL::XXX;
  ok=ok&&construct(l,n,b)&&b.count==n&&exponent_sum(b)==(n==1?2:n+2);
  for(unsigned i=0;i<n;++i)ok=ok&&b.exponent[i]==((!i||i+1==n)?2U:1U);
  unsigned expected=(n>32)+(n>=64)+(n>=128)+(n>=256)+(n>=512)+(n>=888?4:0);
  ok=ok&&b.event_count==expected&&b.active_count==expected-(n>=888?2:0);
  if(n>=888)ok=ok&&b.new_at_888==3&&b.events[4].cancelled&&b.events[7].cancelled;
 }
 ok=ok&&construct(LEVEL::XX,9,b)&&construct(LEVEL::XXX,99,b);
 ok=ok&&construct(LEVEL::XXX,887,b)&&b.active_count==5;
 ok=ok&&construct(LEVEL::XXX,888,b)&&b.active_count==7&&b.event_count==9;
 ok=ok&&!construct(LEVEL::XXX,1000,b)&&b.count==888;
 return ok;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
