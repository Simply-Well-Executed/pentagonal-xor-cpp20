// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_PIKINGSTAR_R05.hpp"
namespace GLONASS::BIOFIZZ::PIKINGSTAR_R06 {
namespace P=PIKINGSTAR_R05;namespace D=P::D;namespace T=P::T;namespace B=D::B;
using T::U;using T::Status;
inline constexpr U page=4096, ceiling=4ULL*1024*1024*1024;
inline constexpr unsigned capacity=32;
enum class Kind:unsigned { BASELINE, STACK, SDK, MODEL, TAPE, EVIDENCE, SCRATCH, CUSTODY };
constexpr bool known(Kind k) noexcept{return static_cast<unsigned>(k)<=7;}
constexpr bool round(U bytes,U& out) noexcept{
 if(!bytes||bytes>ceiling)return false;
 out=((bytes+page-1)/page)*page;return true;
}
struct Baseline {U process{},stack{},sdk{};};
struct Token {U epoch{},ticket{};unsigned slot{};U charged{};};
struct Entry {U ticket{},requested{},charged{};Kind kind{};bool active{};};
struct Summary {U baseline{},leased{},available{},high_water{};unsigned live{};};
// One serialized admission model shared by all participating components.
// Baseline allowances are declarations, NOT measurements. No allocation
// or Windows enforcement occurs here. The native host must bind this to
// actual allocation admission, stack/SDK limits and process-wide evidence.
class Budget {
 U epoch_{},serial_{},baseline_{},high_{};
 B::LEDGER ledger_{B::UNIT::BYTE,0,0,0,0};
 Entry slots_[capacity]{};bool ready_{};
public:
 constexpr Budget() noexcept=default;
 Budget(const Budget&)=delete;Budget& operator=(const Budget&)=delete;
 constexpr bool ready()const noexcept{return ready_;}
 constexpr Status initialize(U epoch,U cap,Baseline b) noexcept{
  if(ready_||!epoch||!cap||cap>ceiling||cap%page)return Status::REJECTED;
  U x{},y{},z{};
  if(!round(b.process,x)||!round(b.stack,y)||!round(b.sdk,z))return Status::REJECTED;
  if(x>cap||y>cap-x||z>cap-x-y)return Status::HOLD;
  baseline_=x+y+z;high_=baseline_;epoch_=epoch;
  ledger_={B::UNIT::BYTE,cap,0,baseline_,cap-baseline_};ready_=true;return Status::PASS;
 }
 constexpr Status reserve(Kind k,U bytes,Token& out) noexcept{
  if(!ready_||!known(k)||static_cast<unsigned>(k)<3||!bytes)return Status::REJECTED;
  U charged{};if(!round(bytes,charged))return Status::HOLD;
  if(serial_==~0ULL)return Status::HOLD;
  unsigned i=0;while(i<capacity&&slots_[i].active)++i;
  if(i==capacity)return Status::HOLD;
  B::LEDGER next{};
  if(B::apply(ledger_,B::UNIT::BYTE,B::OP::RESERVE,charged,next)!=B::STATUS::EXACT)return Status::HOLD;
  ++serial_;slots_[i]={serial_,bytes,charged,k,true};ledger_=next;
  if(ledger_.reservation>high_)high_=ledger_.reservation;
  out={epoch_,serial_,i,charged};return Status::PASS;
 }
 constexpr Status release(Token token) noexcept{
  if(!ready_||token.epoch!=epoch_||token.slot>=capacity)return Status::REJECTED;
  auto& e=slots_[token.slot];
  if(!e.active||token.ticket!=e.ticket||token.charged!=e.charged)return Status::REJECTED;
  B::LEDGER next{};
  if(B::apply(ledger_,B::UNIT::BYTE,B::OP::RELEASE,e.charged,next)!=B::STATUS::EXACT)return Status::HOLD;
  e.active=false;ledger_=next;return Status::PASS;
 }
 constexpr bool audit(Summary& out)const noexcept{
  if(!ready_||!B::balanced(ledger_)||ledger_.unit!=B::UNIT::BYTE||ledger_.expenditure||
   ledger_.allocation>ceiling||ledger_.allocation%page||baseline_>ledger_.reservation||
   high_<ledger_.reservation||high_>ledger_.allocation)return false;
  U sum=baseline_;unsigned live=0;
  for(unsigned i=0;i<capacity;++i){
   const auto& e=slots_[i];if(!e.active)continue;
   U n{};if(!known(e.kind)||static_cast<unsigned>(e.kind)<3||!e.ticket||e.ticket>serial_||
    !round(e.requested,n)||n!=e.charged||n>ledger_.allocation-sum)return false;
   for(unsigned j=0;j<i;++j)if(slots_[j].active&&slots_[j].ticket==e.ticket)return false;
   sum+=n;++live;
  }
  if(sum!=ledger_.reservation)return false;
  out={baseline_,sum-baseline_,ledger_.available,high_,live};return true;
 }
};
// Model-only manifest of object sizes. No inferred compiler stack peak.
// Caller must supply additional working stack, runtime and host costs.
template<unsigned N> struct Footprint {
 static_assert(N>=1&&N<=64);
 inline static constexpr U wide_tape=sizeof(P::Tape<N>);
 inline static constexpr U route_journal=sizeof(PIKINGSTAR_R04::Journal);
 inline static constexpr U scalar_ledger=sizeof(ACCOUNTABILITY_R01::Ledger);
 inline static constexpr U admission=sizeof(Budget);
};
inline constexpr bool NATIVE_ENFORCED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
