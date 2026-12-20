// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_GLITZYTING.hpp"
#include "GLONASS_UNICORN_HYBRIDIZER_RECIPROCAL.hpp"
namespace GLONASS::UNICORN::OCTAPLEX_BANK {
namespace O=::GLONASS::MEMORYGON_ORIGIN;
namespace G=::GLONASS::MEMORYGON_GLITZYTING;
namespace S=HYBRIDIZER::SHORTCODE;
namespace H=HAODA;
using U=O::U;
struct ROUTE {S::ROUTE command{};G::HANDLE page{};U address{};unsigned word{};};
// Explicit logical bank selection; no inference of physical core affinity.
// Caller supplies expected owner and arena range; live lease is checked on read.
constexpr bool bind(const S::ROUTE& command,unsigned width,const S::CAPABILITY& cap,
 const HYBRIDIZER::CUSTODY& custody,G::HANDLE page,U arena_base,unsigned banks,
 U owner,unsigned word,ROUTE& out) noexcept {
 S::ROUTE expected{};U address{};
 const auto& t=page.local.token;const auto& c=page.global;
 if(!arena_base||!banks||banks>8||arena_base>~U{0}-(banks-1)||
 !owner||t.owner!=owner||!t.generation||word>=H::WORDS||
 c.byte||page.local.coordinate.bank||page.local.coordinate.byte||
 c.page!=page.local.coordinate.page||c.page!=t.slot||
 !O::ZIPPER(c,banks,address)||t.arena!=arena_base+c.bank||
 command.request.op!=S::OP::PENTIBIT||command.engine!=S::ENGINE::CPU||
 !S::calculate(command.request,width,cap,custody,command.custody.path,expected)||
 expected.engine!=command.engine||expected.custody.partition!=command.custody.partition||
 expected.custody.generation!=command.custody.generation||
 !custody.permits(command.custody))return false;
 out={command,page,address+U(word)*sizeof(H::U),word};return true;
}
// Rebind against current command custody and directory lease on every read.
// The directory independently verifies actual arena, owner, slot and generation.
template<unsigned K,unsigned N> bool read(const G::DIRECTORY<K,N>& directory,
 const ROUTE& route,const G::LEASE& lease,U arena_base,unsigned banks,U owner,
 unsigned width,const S::CAPABILITY& cap,const HYBRIDIZER::CUSTODY& custody,
 H::ID id,H::PAGE& out) noexcept {
 ROUTE checked{};
 if(!bind(route.command,width,cap,custody,route.page,arena_base,banks,owner,route.word,checked)||
 checked.address!=route.address||!G::J::P::same(route.page.local.token,lease.handle.local.token)||
 route.page.global.bank!=lease.handle.global.bank||
 route.page.global.page!=lease.handle.global.page||
 route.page.global.byte!=lease.handle.global.byte)return false;
 return directory.read(lease,id,out);
}
inline bool regression() noexcept {
 G::DIRECTORY<8,1> d;HYBRIDIZER::CUSTODY c;S::CAPABILITY cap{true,false};
 S::ROUTE command{};G::HANDLE h{},fresh{};G::LEASE l{};H::PAGE p{},out{};
 ROUTE r{};p.word[511]=42;
 if(!d.initialize(100,8,8192,0)||
 !S::calculate({S::OP::PENTIBIT,7,1,1,1},8,cap,c,HYBRIDIZER::PATH::SOUTH,command))return false;
 for(unsigned bank=0;bank<8;++bank){
  if(!d.reserve(bank,7,h)||!d.publish(h,{9,2},p)||!d.acquire(h,0,l)||
   !bind(command,8,cap,c,h,100,8,7,511,r)||
   r.address!=U(bank)*O::BANK+4088||
   !read(d,r,l,100,8,7,8,cap,c,{9,2},out)||out.word[511]!=42)return false;
  auto bad=r;bad.address^=1;out.word[511]=99;
  if(read(d,bad,l,100,8,7,8,cap,c,{9,2},out)||out.word[511]!=99||
   bind(command,8,cap,c,h,100,8,8,511,r)||
   bind(command,8,cap,c,h,100,8,7,512,r))return false;
  auto forged=h;forged.global.bank=8;
  if(bind(command,8,cap,c,forged,100,8,7,0,r)||
   !d.retire(h)||!d.release(l)||!d.recycle(h)||!d.reserve(bank,7,fresh)||
   read(d,r,l,100,8,7,8,cap,c,{9,2},out)||!d.cancel(fresh))return false;
 }
 if(!c.transfer({1,HYBRIDIZER::PATH::SOUTH,HYBRIDIZER::PATH::NORTH,1,true,true}))return false;
 return !bind(command,8,cap,c,h,100,8,7,0,r);
}
static_assert(O::PAGE==4096&&O::CAP==34359738368ULL&&sizeof(H::U)==8);
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
