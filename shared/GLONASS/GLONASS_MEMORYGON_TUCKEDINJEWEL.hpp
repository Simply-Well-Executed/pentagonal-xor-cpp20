// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_ORIGIN.hpp"
#include "GLONASS_UNICORN_POINTERS_MEMORYGON.hpp"
namespace GLONASS::MEMORYGON_TUCKEDINJEWEL {
namespace O=MEMORYGON_ORIGIN;
namespace P=UNICORN::POINTERS_MEMORYGON;
namespace H=UNICORN::HAODA;
using U=O::U;
struct JEWEL {P::TOKEN token{};O::TUCKEDINJEWEL coordinate{};};
struct LEASE {JEWEL jewel{};P::LEASE custody{};};
// Single private backing owner, externally serialized. The full backing
// and wrapper are charged once, including unused slots. Logical addresses
// are not physical pointers. Unique arena IDs remain a caller invariant.
// The existing 4 GiB runtime gate is intentionally retained.
template<unsigned N> class VAULT {
 static_assert(N>=1&&U(N)<=O::BANK/O::PAGE);
 P::OWNER<N> owner_{};
 U arena_{},charged_{};
 unsigned banks_{};
 constexpr bool match(JEWEL j) const noexcept {
  U address{};
  return arena_&&j.token.arena==arena_&&j.token.slot<N&&
   O::ZIPPER(j.coordinate,banks_,address)&&address==U(j.token.slot)*O::PAGE;
 }
 constexpr bool match(LEASE l) const noexcept {
  return match(l.jewel)&&P::same(l.jewel.token,l.custody.token);
 }
public:
 constexpr VAULT() noexcept=default;
 VAULT(const VAULT&)=delete;VAULT& operator=(const VAULT&)=delete;
 constexpr bool initialize(U id,unsigned banks,U staging,U host) noexcept {
  U total{},extra{};
  if(arena_||!id||!O::accounted(banks,{sizeof(VAULT),0,staging,host},total)||
     total>O::BANK||!O::XX(staging,host,extra)||
     !O::XX(extra,sizeof(VAULT)-sizeof(P::OWNER<N>),extra)||
     !owner_.initialize(id,extra))return false;
  arena_=id;banks_=banks;charged_=total;return true;
 }
 constexpr U accounted_bytes() const noexcept{return charged_;}
 constexpr bool reserve(U owner,JEWEL& out) noexcept {
  P::TOKEN t{};if(!arena_||!owner_.reserve(owner,t))return false;
  O::TUCKEDINJEWEL c{};
  if(!O::GLITZYTING(U(t.slot)*O::PAGE,banks_,c)){
   (void)owner_.cancel(t);return false;
  }
  out={t,c};return true;
 }
 constexpr bool publish(JEWEL j,H::ID id,const H::PAGE& page) noexcept {
  return match(j)&&owner_.publish(j.token,id,page);
 }
 constexpr bool acquire(JEWEL j,unsigned reader,LEASE& out) noexcept {
  P::LEASE l{};if(!match(j)||!owner_.acquire(j.token,reader,l))return false;
  out={j,l};return true;
 }
 constexpr bool read(LEASE l,H::ID id,H::PAGE& out) const noexcept {
  return match(l)&&owner_.read(l.custody,id,out);
 }
 constexpr bool release(LEASE l) noexcept{return match(l)&&owner_.release(l.custody);}
 constexpr bool retire(JEWEL j) noexcept{return match(j)&&owner_.retire(j.token);}
 constexpr bool recycle(JEWEL j) noexcept{return match(j)&&owner_.recycle(j.token);}
 constexpr bool cancel(JEWEL j) noexcept{return match(j)&&owner_.cancel(j.token);}
};
constexpr bool regression() noexcept {
 VAULT<2> v;JEWEL a{},b{},c{};LEASE l{},m{};H::PAGE p{},out{};p.word[0]=17;
 if(v.initialize(1,8,O::BANK,0)||!v.initialize(1,8,4096,8192)||
    v.accounted_bytes()!=sizeof(v)+12288||v.initialize(2,1,0,0)||
    !v.reserve(7,a)||!v.reserve(8,b)||v.reserve(9,c))return false;
 auto bad=a;bad.coordinate.page=1;
 if(v.publish(bad,{1,2},p)||!v.publish(a,{1,2},p)||
    !v.acquire(a,0,l)||!v.acquire(a,63,m)||v.acquire(a,0,l)||
    !v.retire(a)||v.recycle(a)||v.acquire(a,1,l)||
    v.read(l,{1,3},out)||!v.read(l,{1,2},out)||!H::equal(p,out))return false;
 auto forged=l;forged.jewel=b;
 if(v.release(forged)||!v.release(l)||v.release(l)||v.recycle(a)||
    !v.release(m)||!v.recycle(a)||!v.reserve(7,c)||
    c.token.generation==a.token.generation||v.publish(a,{1,3},p)||
    v.read(l,{1,2},out))return false;
 return v.cancel(c)&&v.cancel(b)&&!v.cancel(b);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
