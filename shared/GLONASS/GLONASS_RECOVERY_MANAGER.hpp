// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MAIN_MAILBOX.hpp"
#include "GLONASS_MEMORYGON_TETRIS.hpp"
namespace GLONASS::RECOVERY_MANAGER {
namespace S=MEMORYGON_SEAL_CUSTODY;
namespace T=MEMORYGON_TETRIS;
using U=S::U;
inline constexpr bool NATIVE_QUALIFIED=false,OS_DURABILITY=false,RELOCATION_ADMITTED=false,RELEASE_HOLD=true;
enum class PHASE:unsigned {IDLE,INTENT,COPIED,VERIFIED};
struct STATE {U epoch{},revision{},prefix{},page{};unsigned slot{},alpha{};};
struct INTENT {U transaction{},next_epoch{},next_revision{};unsigned next_alpha{};};
constexpr bool same(STATE a,STATE b) noexcept {
 return a.epoch==b.epoch&&a.revision==b.revision&&a.prefix==b.prefix&&a.page==b.page&&a.slot==b.slot&&a.alpha==b.alpha;
}
constexpr bool placement(U page,unsigned alpha,unsigned& out) noexcept {
 if(page>=1048576)return false;
 return T::ycombo({T::VERSION,alpha,unsigned((page/256)%256),unsigned(page%256),T::OP::STAGGER},out);
}
constexpr bool valid(STATE s) noexcept {
 unsigned slot{};return s.epoch&&s.revision&&placement(s.page,s.alpha,slot)&&s.slot==slot;
}
// Single-page serialized reference model. Witness labels are not authenticated.
// No data copying, durable writes, OS operations or admission of physical relocation.
class MANAGER {
 STATE live_{},candidate_{};
 INTENT intent_{};
 U high_transaction_{},copy_witness_{};
 PHASE phase_{};
 bool ready_{};
public:
 constexpr bool initialize(STATE s) noexcept {
  if(ready_||!valid(s))return false;
  live_=s;ready_=true;return true;
 }
 constexpr STATE snapshot() const noexcept {return live_;}
 constexpr PHASE phase() const noexcept {return phase_;}
 constexpr bool begin(INTENT i,bool drained,bool budget_reserved) noexcept {
  if(!ready_||phase_!=PHASE::IDLE||!drained||!budget_reserved||
   !i.transaction||i.transaction<=high_transaction_||live_.epoch==~U{0}||
   live_.revision==~U{0}||live_.prefix==~U{0}||
   i.next_epoch!=live_.epoch+1||i.next_revision!=live_.revision+1)return false;
  unsigned slot{};if(!placement(live_.page,i.next_alpha,slot))return false;
  candidate_={i.next_epoch,i.next_revision,live_.prefix+1,live_.page,slot,i.next_alpha};
  intent_=i;high_transaction_=i.transaction;phase_=PHASE::INTENT;return true;
 }
 constexpr bool copied(U transaction,U witness) noexcept {
  if(phase_!=PHASE::INTENT||transaction!=intent_.transaction||!witness)return false;
  copy_witness_=witness;phase_=PHASE::COPIED;return true;
 }
 constexpr bool verify(U transaction,U independent_label,bool equal_payload) noexcept {
  if(phase_!=PHASE::COPIED||transaction!=intent_.transaction||!independent_label||
   independent_label==copy_witness_||!equal_payload)return false;
  phase_=PHASE::VERIFIED;return true;
 }
 constexpr bool commit(U transaction,bool publication_witness) noexcept {
  if(phase_!=PHASE::VERIFIED||transaction!=intent_.transaction||!publication_witness)return false;
  live_=candidate_;clear_pending();return true;
 }
 // Model interruption before commit: keep old prefix and retire intent.
 // External cleanup is required before caller may attest another reservation.
 constexpr bool interrupt(bool staging_released) noexcept {
  if(phase_==PHASE::IDLE||!staging_released)return false;
  clear_pending();return true;
 }
private:
 constexpr void clear_pending() noexcept {
  candidate_={};intent_={};copy_witness_=0;phase_=PHASE::IDLE;
 }
};
constexpr bool regression() noexcept {
 const STATE old{1,7,4,257,1,0};
 for(unsigned cut=0;cut<4;++cut){
  MANAGER m;if(!m.initialize(old)||m.begin({1,2,8,1},false,true)||
   m.begin({1,2,8,1},true,false)||!m.begin({1,2,8,1},true,true))return false;
  if(cut>=1&&!m.copied(1,11))return false;
  if(cut>=2&&(m.verify(1,11,true)||m.verify(1,12,false)||!m.verify(1,12,true)))return false;
  if(!same(m.snapshot(),old))return false;
  if(cut<3){
   if(m.interrupt(false)||!m.interrupt(true)||!same(m.snapshot(),old)||
      m.begin({1,2,8,1},true,true)||!m.begin({2,2,8,1},true,true)||
      !m.interrupt(true))return false;
  }else{
   if(m.commit(2,true)||m.commit(1,false)||!m.commit(1,true)||
      !same(m.snapshot(),{2,8,5,257,2,1})||m.commit(1,true)||m.interrupt(true))return false;
  }
 }
 return true;
}
static_assert(regression());
}
