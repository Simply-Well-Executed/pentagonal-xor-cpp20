// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_GOLDILOCKS_TRAVERSAL.hpp"
namespace PRINTEXAS::GOLDILOCKS::SIX_DIRECTION {
// Proposed engineering interpretation of six-sided traversal: all volume
// coordinates in each of six ordered axis passes, not just visible faces.
// Pass and visit ordinal are provenance, never canonical identity.
enum class PASS:unsigned { ROOM_PLUS,ROOM_MINUS,FLOOR_PLUS,FLOOR_MINUS,WING_PLUS,WING_MINUS };
struct VISIT {PASS pass{};unsigned visit{},canonical{};Vec9a address{};};
constexpr bool shape(LEVEL level,unsigned (&extent)[3]) noexcept {
 if(!capacity(level))return false;
 extent[0]=ROOMS;extent[1]=level==LEVEL::FLAT?1:ROOMS;
 extent[2]=level==LEVEL::MANSION?ROOMS:1;return true;
}
constexpr bool at(LEVEL level,PASS pass,unsigned visit,VISIT& out) noexcept {
 unsigned extent[3]{},v[3]{};
 const unsigned p=static_cast<unsigned>(pass);
 if(p>=6||!shape(level,extent)||visit>=capacity(level))return false;
 const unsigned axis=p/2,b=(axis+1)%3,c=(axis+2)%3;
 v[axis]=visit%extent[axis];v[b]=(visit/extent[axis])%extent[b];v[c]=visit/(extent[axis]*extent[b]);
 if(p%2)v[axis]=extent[axis]-1-v[axis];
 VISIT result{pass,visit,0,{}};result.address.room=v[0];result.address.floor=v[1];result.address.wing=v[2];
 if(!ordinal(level,result.address,result.canonical))return false;
 out=result;return true;
}
constexpr bool inverse(LEVEL level,PASS pass,const Vec9a& address,unsigned& out) noexcept {
 unsigned extent[3]{},canonical=0;
 const unsigned p=static_cast<unsigned>(pass);
 if(p>=6||!shape(level,extent)||!ordinal(level,address,canonical))return false;
 const unsigned v[]={unsigned(address.room),unsigned(address.floor),unsigned(address.wing)};
 const unsigned a=p/2,b=(a+1)%3,c=(a+2)%3;
 const unsigned inner=p%2?extent[a]-1-v[a]:v[a];
 out=(v[c]*extent[b]+v[b])*extent[a]+inner;return true;
}
struct CURSOR {LEVEL level{};unsigned pass{},next{};};
struct BATCH {VISIT visits[ROOMS]{};unsigned count{};};
constexpr bool valid(const CURSOR& c) noexcept {
 const unsigned cap=capacity(c.level);
 return cap&&(c.pass<6?c.next<cap:c.pass==6&&c.next==0);
}
constexpr bool start(LEVEL level,CURSOR& out) noexcept {
 if(!capacity(level))return false;out={level,0,0};return true;
}
constexpr STATUS step(CURSOR& cursor,unsigned requested,BATCH& out) noexcept {
 if(!valid(cursor)||!requested||requested>ROOMS)return STATUS::CONTRADICTED;
 if(cursor.pass==6)return STATUS::EMPTY;
 CURSOR c=cursor;BATCH b{};
 // No implicit face or axis omission; batches may cross pass boundaries.
 while(b.count<requested&&c.pass<6){
  if(!at(c.level,static_cast<PASS>(c.pass),c.next,b.visits[b.count]))return STATUS::CONTRADICTED;
  ++b.count;if(++c.next==capacity(c.level)){c.next=0;++c.pass;}
 }
 cursor=c;out=b;return STATUS::ACCEPTED;
}
inline constexpr bool RELEASE_HOLD=true;
}
