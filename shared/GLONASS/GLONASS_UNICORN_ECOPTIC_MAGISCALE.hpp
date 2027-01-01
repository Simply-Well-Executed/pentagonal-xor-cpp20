// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HAODA_MEMORYGON.hpp"
namespace GLONASS::UNICORN::ECOPTIC {
using U=unsigned long long;
inline constexpr U CAP=4294967296ULL,PAGE_BYTES=4096;
inline constexpr unsigned WIDTH=8,MAX_DRAW=7;
enum class ROLE {MAIN,DRAW,GUARD,SHARED};
// Host-provided physical-core representatives, sorted by stable identity.
// Capability flags alone never establish independent OS scheduling capacity.
struct CORE {U id{};bool available{},pin_verified{},assist_verified{},guard_verified{};};
struct GROUP {U main{},guard{},draw[MAX_DRAW]{};unsigned draws{};bool pancake{},integrated_guard{};};
struct TOTAL {U cores{},groups{},draws{},dedicated_guards{},integrated_guards{},shared{},unused{};};
// A plan uses caller-owned bounded storage, not a fixed global worker count.
// Prefer eight-core groups. If integrated guard is not evidenced, reserve
// one core within the group, reducing draw capacity to six. For a small
// remainder use an explicit shared fallback rather than assuming a guard.
template<unsigned N> constexpr bool magiscale(const CORE (&c)[N],unsigned n,
 GROUP (&out)[N],TOTAL& summary) noexcept {
 if(!n||n>N)return false;
 for(unsigned i=0;i<n;++i)if(!c[i].id||(i&&c[i-1].id>=c[i].id))return false;
 GROUP staged[N]{};TOTAL t{};
 unsigned cursor=0;
 while(cursor<n){
  unsigned ids[WIDTH]{},k=0;
  while(cursor<n&&k<WIDTH){if(c[cursor].available)ids[k++]=cursor;++cursor;}
  if(!k)break;
  t.cores+=k;
  unsigned m=0;
  for(unsigned i=0;i<k;++i){
   const auto& a=c[ids[i]];const auto& b=c[ids[m]];
   if(a.pin_verified&&a.assist_verified&&a.guard_verified&&
      !(b.pin_verified&&b.assist_verified&&b.guard_verified))m=i;
  }
  GROUP g{};g.main=c[ids[m]].id;
  if(k==1){g.pancake=true;++t.shared;}
  else {
   const auto& a=c[ids[m]];
   g.integrated_guard=a.pin_verified&&a.assist_verified&&a.guard_verified;
   unsigned guard=k;
   if(g.integrated_guard)++t.integrated_guards;
   else if(k>=3){for(unsigned i=k;i>0;--i)if(i-1!=m){guard=i-1;break;}
    g.guard=c[ids[guard]].id;++t.dedicated_guards;}
   else { // No safe separate guard on two unqualified cores: explicit fallback.
    g.pancake=true;++t.shared;++t.unused;
   }
   if(!g.pancake)for(unsigned i=0;i<k;++i)if(i!=m&&i!=guard)g.draw[g.draws++]=c[ids[i]].id;
  }
  t.draws+=g.draws;staged[t.groups++]=g;
 }
 if(!t.groups||t.cores!=t.groups+t.draws+t.dedicated_guards+t.unused)return false;
 for(unsigned i=0;i<N;++i)out[i]=staged[i];summary=t;return true;
}
// Aggregate page-aligned admission across groups, including caller-reported
// metadata, staging and host overhead. This is a ledger, not an OS allocator.
class BUDGET {
 U reserved_{},overhead_{};
public:
 constexpr bool initialize(U overhead) noexcept {
  if(reserved_||overhead>CAP)return false;
  overhead_=overhead;return true;
 }
 constexpr bool reserve(U pages) noexcept {
  if(!pages||pages>(CAP-overhead_-reserved_)/PAGE_BYTES)return false;
  reserved_+=pages*PAGE_BYTES;return true;
 }
 constexpr bool release(U pages) noexcept {
  if(!pages||pages>reserved_/PAGE_BYTES)return false;
  reserved_-=pages*PAGE_BYTES;return true;
 }
 constexpr U available() const noexcept{return CAP-overhead_-reserved_;}
};
constexpr bool regression() noexcept {
 CORE c[64]{};GROUP g[64]{};TOTAL t{};
 for(unsigned i=0;i<64;++i)c[i]={U(i)+1,true,true,false,false};
 for(unsigned i=0;i<64;i+=8){c[i].assist_verified=true;c[i].guard_verified=true;}
 for(unsigned n=8;n<=64;n+=8){
  if(!magiscale(c,n,g,t)||t.groups!=n/8||t.draws!=7*(n/8)||t.integrated_guards!=n/8)return false;
 }
 c[0].guard_verified=false;
 if(!magiscale(c,8,g,t)||t.draws!=6||t.dedicated_guards!=1||g[0].guard!=8)return false;
 if(!magiscale(c,1,g,t)||!g[0].pancake||t.draws)return false;
 if(!magiscale(c,2,g,t)||!g[0].pancake||t.unused!=1)return false;
 BUDGET b;return b.initialize(PAGE_BYTES)&&b.reserve(CAP/PAGE_BYTES-1)&&
 !b.reserve(1)&&b.available()==0&&b.release(1)&&b.available()==PAGE_BYTES;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,HOST_DISCOVERY_VERIFIED=false,
 AFFINITY_VERIFIED=false,RELEASE_HOLD=true;
}
