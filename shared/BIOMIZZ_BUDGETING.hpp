// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::BIOMIZZ_BUDGETING {
using U=unsigned long long;
inline constexpr U TING_FS=10, MAX_U=~U(0);
enum class STATUS { EXACT,HOLD,UNDEFINED };
enum class UNIT { LOGICAL_TING,BYTE,COUNT };
enum class OP { RESERVE,SPEND_RESERVED,RELEASE,SPEND_AVAILABLE };
struct LEDGER {UNIT unit;U allocation,expenditure,reservation,available;};
constexpr bool balanced(const LEDGER& b) noexcept {
 bool ok=true;
 ok=ok&&(b.unit==UNIT::LOGICAL_TING||b.unit==UNIT::BYTE||b.unit==UNIT::COUNT);
 ok=ok&&b.expenditure<=b.allocation;
 if(!ok)return false;
 U rest=b.allocation-b.expenditure;
 ok=ok&&b.reservation<=rest;
 return ok&&b.available==rest-b.reservation;
}
// Output remains unchanged on failure; no wraparound or implicit units.
constexpr STATUS apply(const LEDGER& b,UNIT unit,OP op,U amount,LEDGER& out) noexcept {
 if(!balanced(b)||unit!=b.unit)return STATUS::UNDEFINED;
 LEDGER v=b;
 switch(op){
 case OP::RESERVE:
  if(amount>v.available)return STATUS::HOLD;
  v.available-=amount;v.reservation+=amount;break;
 case OP::SPEND_RESERVED:
  if(amount>v.reservation)return STATUS::HOLD;
  v.reservation-=amount;v.expenditure+=amount;break;
 case OP::RELEASE:
  if(amount>v.reservation)return STATUS::HOLD;
  v.reservation-=amount;v.available+=amount;break;
 case OP::SPEND_AVAILABLE:
  if(amount>v.available)return STATUS::HOLD;
  v.available-=amount;v.expenditure+=amount;break;
 default:return STATUS::UNDEFINED;
 }
 if(!balanced(v))return STATUS::HOLD;
 out=v;return STATUS::EXACT;
}
// One event per explicitly admitted logical operation, not source line or CPU cycle.
enum class EVENT { CALCULATION,TABULATION,SERIALIZATION };
struct LOGICAL_TIME {U calculation{},tabulation{},serialization{},femtoseconds{};};
struct REEL_TIME {U measured_ticks{},ticks_per_second{};bool witnessed=false;};
// Physical measurements are separate; no conversion from logical cost to latency.
constexpr STATUS charge(const LEDGER& b,const LOGICAL_TIME& t,EVENT event,LEDGER& out,LOGICAL_TIME& time) noexcept {
 if(!balanced(b)||b.unit!=UNIT::LOGICAL_TING)return STATUS::UNDEFINED;
 if(t.calculation>MAX_U-t.tabulation)return STATUS::UNDEFINED;
 U count=t.calculation+t.tabulation;
 if(count>MAX_U-t.serialization)return STATUS::UNDEFINED;
 count+=t.serialization;
 if(count>MAX_U/TING_FS||t.femtoseconds!=count*TING_FS||count!=b.expenditure)return STATUS::UNDEFINED;
 if(count==MAX_U/TING_FS)return STATUS::HOLD;
 LOGICAL_TIME next=t;LEDGER v{};
 switch(event){case EVENT::CALCULATION:++next.calculation;break;
 case EVENT::TABULATION:++next.tabulation;break;
 case EVENT::SERIALIZATION:++next.serialization;break;
 default:return STATUS::UNDEFINED;}
 auto s=apply(b,b.unit,OP::SPEND_RESERVED,1,v);
 if(s!=STATUS::EXACT)return s;
 next.femtoseconds+=TING_FS;out=v;time=next;return STATUS::EXACT;
}
constexpr bool regression() noexcept {
 bool ok=true;LEDGER b{UNIT::LOGICAL_TING,3,0,0,3};LOGICAL_TIME t{};
 ok=ok&&apply(b,b.unit,OP::RESERVE,3,b)==STATUS::EXACT;
 ok=ok&&charge(b,t,EVENT::CALCULATION,b,t)==STATUS::EXACT;
 ok=ok&&charge(b,t,EVENT::TABULATION,b,t)==STATUS::EXACT;
 ok=ok&&charge(b,t,EVENT::SERIALIZATION,b,t)==STATUS::EXACT;
 ok=ok&&balanced(b)&&b.expenditure==3&&b.reservation==0&&t.femtoseconds==30;
 ok=ok&&charge(b,t,EVENT::CALCULATION,b,t)==STATUS::HOLD&&t.femtoseconds==30;
 ok=ok&&apply(b,UNIT::BYTE,OP::RESERVE,1,b)==STATUS::UNDEFINED;
 LEDGER edge{UNIT::COUNT,MAX_U,0,0,MAX_U};
 ok=ok&&apply(edge,edge.unit,OP::RESERVE,MAX_U,edge)==STATUS::EXACT;
 ok=ok&&apply(edge,edge.unit,OP::SPEND_RESERVED,MAX_U,edge)==STATUS::EXACT&&balanced(edge);
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
