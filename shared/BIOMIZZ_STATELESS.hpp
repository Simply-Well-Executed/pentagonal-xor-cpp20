// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOMIZZ_XHTML_STRICT.hpp"
namespace GLONASS::BIOMIZZ_STATELESS {
namespace B=::GLONASS::BIOMIZZ_BUDGETING;
namespace O=::GLONASS::BIOMIZZ_OPTIMAL;
namespace X=::GLONASS::BIOMIZZ_XHTML_STRICT;
using U=B::U;
enum class STATE { CONTINUE, STATELESS, ROLLBACK, HOLD, UNDEFINED };
struct HANGOVER {U record{},scope{},contract{},spent{};};
struct WITNESS {U record{},scope{},contract{};bool complete=false,verified=false;};
struct CLOSURE {STATE state=STATE::HOLD;U spent{},remaining{},saved{};bool comparable=false;};
// Compare only the same workload and counting contract. Record IDs are
// caller-supplied references, not authentication. No durable rollback here.
constexpr STATE assess(U allocation,U spent,bool complete,bool verified) noexcept {
 bool ok=true;ok=ok&&spent<=allocation;
 if(!ok)return STATE::ROLLBACK;
 if(spent<allocation)return complete?STATE::HOLD:STATE::CONTINUE;
 return complete&&verified?STATE::STATELESS:STATE::HOLD;
}
constexpr STATE reconcile(const HANGOVER& baseline,const WITNESS& w,
 const B::LEDGER& ledger,const B::LOGICAL_TIME& t,CLOSURE& out) noexcept {
 if(!baseline.record||!baseline.scope||!baseline.contract||!w.record||
 w.record==baseline.record||w.scope!=baseline.scope||w.contract!=baseline.contract||
 ledger.unit!=B::UNIT::LOGICAL_TING)return STATE::UNDEFINED;
 if(ledger.expenditure>ledger.allocation)return STATE::ROLLBACK;
 if(!B::balanced(ledger))return STATE::UNDEFINED;
 if(t.calculation>B::MAX_U-t.tabulation)return STATE::UNDEFINED;
 U count=t.calculation+t.tabulation;
 if(count>B::MAX_U-t.serialization)return STATE::UNDEFINED;
 count+=t.serialization;
 if(count>B::MAX_U/B::TING_FS||t.femtoseconds!=count*B::TING_FS||
 count!=ledger.expenditure)return STATE::UNDEFINED;
 CLOSURE c{};c.spent=count;c.remaining=ledger.allocation-count;
 c.state=assess(ledger.allocation,count,w.complete,w.verified);
 c.comparable=w.complete&&w.verified;
 if(c.comparable&&count<baseline.spent)c.saved=baseline.spent-count;
 out=c;return c.state;
}
// DEKATANA proposes a tighter budget only after equivalent completed work
// is witnessed. No claim of globally minimal cost; baseline is never mutated.
constexpr STATE dekatana(const HANGOVER& baseline,const WITNESS& w,
 const B::LEDGER& ledger,const B::LOGICAL_TIME& time,U& next) noexcept {
 CLOSURE c{};auto s=reconcile(baseline,w,ledger,time,c);
 if(s==STATE::UNDEFINED||s==STATE::ROLLBACK)return s;
 if(!c.comparable||!c.saved)return STATE::HOLD;
 next=c.spent;return STATE::STATELESS==s?STATE::STATELESS:STATE::HOLD;
}
constexpr bool regression() noexcept {
 bool ok=true;HANGOVER h{1,1,1,22};WITNESS w{2,1,1,true,true};
 B::LEDGER b{B::UNIT::LOGICAL_TING,22,22,0,0};
 B::LOGICAL_TIME t{20,1,1,220};CLOSURE c{};
 ok=ok&&reconcile(h,w,b,t,c)==STATE::STATELESS&&c.saved==0;
 w.verified=false;ok=ok&&reconcile(h,w,b,t,c)==STATE::HOLD;
 w.verified=true;ok=ok&&assess(22,23,true,true)==STATE::ROLLBACK;
 ok=ok&&assess(22,21,false,false)==STATE::CONTINUE;
 ok=ok&&assess(22,22,false,true)==STATE::HOLD;
 b={B::UNIT::LOGICAL_TING,20,20,0,0};t={18,1,1,200};
 U next=0;ok=ok&&dekatana(h,w,b,t,next)==STATE::STATELESS&&next==20&&h.spent==22;
 w.contract=2;ok=ok&&reconcile(h,w,b,t,c)==STATE::UNDEFINED;
 return ok;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
