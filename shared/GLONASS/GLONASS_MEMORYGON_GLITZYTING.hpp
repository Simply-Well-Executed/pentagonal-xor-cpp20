// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_TUCKEDINJEWEL.hpp"
namespace GLONASS::MEMORYGON_GLITZYTING {
namespace O=MEMORYGON_ORIGIN;
namespace J=MEMORYGON_TUCKEDINJEWEL;
namespace H=UNICORN::HAODA;
using U=O::U;
struct HANDLE {J::JEWEL local{};O::TUCKEDINJEWEL global{};};
struct LEASE {HANDLE handle{};J::LEASE local{};};
// Sparse logical bank directory: each bank has N privately backed slots.
// All K vaults exist in the object and are charged even when inactive.
// External serialization and globally unique arena ID ranges are required.
// No native allocation, physical affinity or process-wide cap enforcement.
template<unsigned K,unsigned N> class DIRECTORY {
 static_assert(K>=1&&K<=8&&N>=1&&U(N)<=O::BANK/O::PAGE);
 J::VAULT<N> vault_[K]{};
 U base_{},charged_{};
 unsigned active_{};
 constexpr bool route(HANDLE h,unsigned& index) const noexcept {
  U address{};
  if(!base_||h.global.bank>=active_||h.global.byte||
     !O::ZIPPER(h.global,active_,address)||
     h.local.coordinate.bank||h.local.coordinate.byte||
     h.local.coordinate.page!=h.global.page||h.global.page>=N||
     h.local.token.slot!=h.global.page||
     h.local.token.arena!=base_+h.global.bank)return false;
  index=static_cast<unsigned>(h.global.bank);return true;
 }
 constexpr bool route(LEASE l,unsigned& index) const noexcept {
  const auto& a=l.handle.local;const auto& b=l.local.jewel;
  return route(l.handle,index)&&J::P::same(a.token,b.token)&&
   a.coordinate.bank==b.coordinate.bank&&a.coordinate.page==b.coordinate.page&&
   a.coordinate.byte==b.coordinate.byte;
 }
public:
 DIRECTORY() noexcept=default;
 DIRECTORY(const DIRECTORY&)=delete;DIRECTORY& operator=(const DIRECTORY&)=delete;
 bool initialize(U base,unsigned active,U staging,U host) noexcept {
  U total{};
  if(base_||!base||!active||active>K||base>~U{0}-(K-1)||
     !O::accounted(active,{sizeof(DIRECTORY),0,staging,host},total)||
     total>O::BANK)return false;
  // All checks for fresh vault initialization are implied by the aggregate
  // preflight: nonzero unique IDs, valid one-bank geometry, bounded size.
  for(unsigned i=0;i<active;++i)
   if(!vault_[i].initialize(base+i,1,0,0))return false;
  base_=base;active_=active;charged_=total;return true;
 }
 U accounted_bytes() const noexcept{return charged_;}
 bool reserve(unsigned bank,U owner,HANDLE& out) noexcept {
  if(!base_||bank>=active_)return false;
  J::JEWEL j{};if(!vault_[bank].reserve(owner,j))return false;
  out={j,{bank,j.coordinate.page,0}};return true;
 }
 bool publish(HANDLE h,H::ID id,const H::PAGE& p) noexcept {
  unsigned i{};return route(h,i)&&vault_[i].publish(h.local,id,p);
 }
 bool acquire(HANDLE h,unsigned consumer,LEASE& out) noexcept {
  unsigned i{};J::LEASE l{};
  if(!route(h,i)||!vault_[i].acquire(h.local,consumer,l))return false;
  out={h,l};return true;
 }
 bool read(LEASE l,H::ID id,H::PAGE& out) const noexcept {
  unsigned i{};return route(l,i)&&vault_[i].read(l.local,id,out);
 }
 bool release(LEASE l) noexcept {
  unsigned i{};return route(l,i)&&vault_[i].release(l.local);
 }
 bool retire(HANDLE h) noexcept {
  unsigned i{};return route(h,i)&&vault_[i].retire(h.local);
 }
 bool recycle(HANDLE h) noexcept {
  unsigned i{};return route(h,i)&&vault_[i].recycle(h.local);
 }
 bool cancel(HANDLE h) noexcept {
  unsigned i{};return route(h,i)&&vault_[i].cancel(h.local);
 }
};
inline bool regression() noexcept {
 DIRECTORY<8,1> d;HANDLE h[8]{},fresh{};LEASE l[8]{};
 H::PAGE p{},out{};
 if(d.initialize(~U{0},8,0,0)||d.initialize(1,8,O::BANK,0)||
    !d.initialize(1,8,O::PAGE,O::PAGE)||
    d.accounted_bytes()!=sizeof(d)+2*O::PAGE)return false;
 for(unsigned i=0;i<8;++i){
  p.word[0]=i+1;U address{};
  if(!d.reserve(i,7,h[i])||!O::ZIPPER(h[i].global,8,address)||
     address!=U(i)*O::BANK||!d.publish(h[i],{1,2},p)||
     !d.acquire(h[i],0,l[i])||d.reserve(i,8,fresh))return false;
 }
 auto wrong=l[0];wrong.handle.global.bank=7;
 if(d.read(wrong,{1,2},out)||d.release(wrong))return false;
 for(unsigned i=0;i<8;++i){
  if(!d.read(l[i],{1,2},out)||out.word[0]!=i+1||
     !d.retire(h[i])||d.recycle(h[i])||!d.release(l[i])||
     !d.recycle(h[i])||!d.reserve(i,7,fresh)||
     fresh.local.token.generation==h[i].local.token.generation||
     d.read(l[i],{1,2},out)||!d.cancel(fresh))return false;
 }
 DIRECTORY<3,1> partial;
 return partial.initialize(100,2,0,0)&&!partial.reserve(2,7,fresh)&&
  partial.accounted_bytes()==sizeof(partial);
}
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
