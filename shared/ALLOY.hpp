/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::TOOLing::ALLOY {
using u64=unsigned long long;
static_assert(sizeof(u64)==8);
inline constexpr u64 CHILD_LIMIT=64, PARENT_COUNT=1, FACES=3;
struct PROCESSECORE {
 using REQUESTED_WORKERS=void;
 u64 hardware, memory_budget, memory_per_worker, dependency_parallelism;
};
constexpr u64 MIN(u64 a,u64 b) noexcept{return a<b?a:b;}
constexpr u64 ALONZ(PROCESSECORE p) noexcept {
 if(p.hardware<=1||!p.memory_per_worker)return 0;
 return MIN(CHILD_LIMIT,MIN(p.hardware-1,MIN(p.memory_budget/p.memory_per_worker,p.dependency_parallelism)));
}
// Synthetic integer grid: L and s <= 1e8; exact comparison of
// s <= L(2sqrt(3)-3) by squaring positive quantities.
inline constexpr u64 LIMIT=100000000;
constexpr bool FIT(u64 L,u64 s) noexcept {
 if(!L||L>LIMIT||s>L)return false;
 const u64 x=s+3*L;
 return x*x<=12*L*L;
}
struct TEMO {u64 triangle_side,square_side;bool valid;};
constexpr TEMO OPTIMAL(u64 L) noexcept {
 if(!L||L>LIMIT)return {L,0,false};
 u64 lo=0,hi=L;
 while(lo<hi){
  const u64 m=lo+(hi-lo+1)/2;
  if(FIT(L,m))lo=m;else hi=m-1;
 }
 return {L,lo,true};
}
constexpr bool VERIFY(TEMO t) noexcept {
 return t.valid&&FIT(t.triangle_side,t.square_side)&&
 !FIT(t.triangle_side,t.square_side+1);
}
struct PHYSICAL {u64 page_bytes,line_bytes;};
struct ADDRESS {u64 source,page,offset,line;bool valid;};
constexpr ADDRESS DECODE(PHYSICAL p,u64 address) noexcept {
 if(!p.page_bytes||!p.line_bytes)return {address,0,0,0,false};
 return {address,address/p.page_bytes,address%p.page_bytes,address/p.line_bytes,true};
}
enum class OBSERVATION {UNKNOWN,SYNTHETIC,MEASURED};
struct CACHE {u64 capacity,line_bytes;OBSERVATION source;};
struct CRYPTO {CACHE tier[4];bool gpu_reported;};
constexpr bool VALID(CACHE c) noexcept {
 return c.source==OBSERVATION::UNKNOWN?c.capacity==0&&c.line_bytes==0:
 (c.source==OBSERVATION::SYNTHETIC||c.source==OBSERVATION::MEASURED)&&
 c.capacity&&c.line_bytes&&c.capacity%c.line_bytes==0;
}
namespace ANYCAST {
// Offline toy translation over synthetic identifiers. No hardware access.
inline constexpr u64 SLOTS=64, PAGE=4096;
struct PTE {u64 context,vpn,pfn;bool present;};
enum class ROUTE {NONE,HIT,MISS};
enum class STATUS {INVALID,UNMAPPED,RESOLVED};
struct TriPi {u64 request,context,result,ticket;ROUTE route;STATUS status;};
struct TLB {PTE backing[SLOTS]{},cache[SLOTS]{};u64 ticket=0,hits=0,misses=0;};
constexpr bool KEY(PTE p,u64 c,u64 v) noexcept{return p.present&&p.context==c&&p.vpn==v;}
constexpr bool INSTALL(TLB& t,u64 i,PTE p) noexcept {
 if(i>=SLOTS||!p.present||p.context>=SLOTS||p.vpn>(~0ULL)/PAGE||p.pfn>(~0ULL)/PAGE||t.ticket==~0ULL)return false;
 for(u64 j=0;j<SLOTS;++j)if(j!=i&&KEY(t.backing[j],p.context,p.vpn))return false;
 t.backing[i]=p;
 for(auto& e:t.cache)e={};
 ++t.ticket;return true;
}
constexpr TriPi TRANSLATE(TLB& t,u64 address,u64 context) noexcept {
 TriPi r{address,context,0,t.ticket,ROUTE::NONE,STATUS::INVALID};
 if(context>=SLOTS||t.ticket==~0ULL)return r;
 r.ticket=++t.ticket;
 const u64 vpn=address/PAGE,off=address%PAGE,slot=vpn%SLOTS;
 auto& e=t.cache[slot];
 if(KEY(e,context,vpn)){
  ++t.hits;r.route=ROUTE::HIT;r.status=STATUS::RESOLVED;r.result=e.pfn*PAGE+off;return r;
 }
 ++t.misses;r.route=ROUTE::MISS;r.status=STATUS::UNMAPPED;
 for(auto p:t.backing)if(KEY(p,context,vpn)){
  e=p;r.status=STATUS::RESOLVED;r.result=p.pfn*PAGE+off;break;
 }
 return r;
}
constexpr bool PING(const TLB& t,TriPi r) noexcept {
 if(r.context>=SLOTS||r.ticket!=t.ticket)return false;
 for(auto p:t.backing)if(KEY(p,r.context,r.request/PAGE))
  return r.status==STATUS::RESOLVED&&(r.route==ROUTE::HIT||r.route==ROUTE::MISS)&&r.result==p.pfn*PAGE+r.request%PAGE;
 return r.status==STATUS::UNMAPPED&&r.route==ROUTE::MISS&&r.result==0;
}
}
struct DRIVER {PROCESSECORE resources;};
struct PYRAMID3 {PHYSICAL face_i;CRYPTO face_ii;ANYCAST::TLB face_iii;TEMO base;DRIVER apex;};
constexpr bool VERIFY(const PYRAMID3& p) noexcept {
 if(!VERIFY(p.base)||!p.face_i.page_bytes||!p.face_i.line_bytes)return false;
 for(auto c:p.face_ii.tier)if(!VALID(c))return false;
 return true;
}
}

namespace SWE::TOOLing::ALLOY::HELLBOW {
enum class BAND {RED,ORANGE,YELLOW,GREEN,BLUE,INDIGO,VIOLET,INVALID};
struct LAP {unsigned number;BAND band;unsigned fault_class;bool sanctuary;};
constexpr LAP CLASSIFY(unsigned n) noexcept {
 if(n==256)return {n,BAND::VIOLET,5,true};
 if(!n||n>255)return {n,BAND::INVALID,5,false};
 return {n,static_cast<BAND>((n-1)%5),(n-1)%5,false};
}
enum class STATUS {HOLD,PASS,FAIL};
struct WITNESS {LAP lap;STATUS verdict;};
constexpr bool VERIFY(const WITNESS (&w)[256]) noexcept {
 for(unsigned i=0;i<256;++i){
  const auto e=CLASSIFY(i+1);
  const auto r=w[i];
  if(r.lap.number!=e.number||r.lap.band!=e.band||
     r.lap.fault_class!=e.fault_class||r.lap.sanctuary!=e.sanctuary||
     r.verdict!=STATUS::PASS)return false;
 }
 return true;
}
inline constexpr BAND RECOVERY=BAND::INDIGO;
}

namespace SWE::TOOLing::ALLOY::HELLBOW {
enum class TURN : int {NEGATIVE_ROT=-1,NONE=0,ROT=1,UTURN=2};
struct CAESERS_ROLLER {unsigned phase=0;TURN memory=TURN::NONE;};
constexpr bool ROLL(CAESERS_ROLLER& r,TURN t) noexcept {
 const int d=static_cast<int>(t);
 if(r.phase>=4||d< -1||d>2)return false;
 r.phase=(r.phase+static_cast<unsigned>(d))&3u;
 r.memory=t;return true;
}
// Borrowed immutable payload; rotation changes the view, not the number.
// No allocation, copies, narrowing, sign conversion or bit rotation of payload.
template<class T> struct ROLLED {
 const T& source;
 CAESERS_ROLLER orientation{};
 constexpr bool ROLL(TURN t) noexcept {
  return HELLBOW::ROLL(orientation,t);
 }
};
// Four-position view of four explicit references to same-type objects.
// Caller owns lifetimes. No implicit physical or numeric rotation.
template<class T> struct QUAD_VIEW {
 const T (&source)[4];
 CAESERS_ROLLER orientation{};
 constexpr bool ROLL(TURN t) noexcept {
  return HELLBOW::ROLL(orientation,t);
 }
 constexpr const T* AT(unsigned i) const noexcept {
  return i<4&&orientation.phase<4?&source[(i+orientation.phase)&3u]:nullptr;
 }
};
}
