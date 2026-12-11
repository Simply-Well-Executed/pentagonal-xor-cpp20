// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_MONKEY_GRIP_LEDGER.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::MONKEY_PAW {
namespace G=MONKEY_GRIP;
inline constexpr bool RELEASE_HOLD=true,NATIVE_MUTATION_ENABLED=false;
enum class MODE { OPEN,CLOSED };
enum class OP { READ,WRITE,RECOVER,ADMIN };
enum class RESULT { HOLD,DENIED,ELIGIBLE };
struct PAW { MODE mode{MODE::OPEN}; U generation{},last_receipt{}; };
struct EVIDENCE {
 bool authenticated{},authorized{},local_scope{},storage_custody{},integrity{};
 bool durable_admission{};
};
constexpr RESULT admit(const PAW& p,OP op,const EVIDENCE& e) noexcept {
 if(static_cast<unsigned>(op)>3||static_cast<unsigned>(p.mode)>1||
 p.mode==MODE::CLOSED||!e.authenticated||!e.authorized||!e.local_scope)
  return RESULT::DENIED;
 if(!e.storage_custody||!e.integrity)return RESULT::HOLD;
 if(op!=OP::READ&&!e.durable_admission)return RESULT::HOLD;
 return RESULT::ELIGIBLE;
}
struct CHOICE { MODE requested; U generation,receipt;bool authenticated,authorized,explicit_choice; };
constexpr bool choose(PAW& p,const CHOICE& c) noexcept {
 if(static_cast<unsigned>(p.mode)>1||static_cast<unsigned>(c.requested)>1||
 !c.authenticated||!c.authorized||!c.explicit_choice||
 p.generation==~U{0}||c.generation!=p.generation+1||
 !c.receipt||c.receipt<=p.last_receipt||p.mode==c.requested)return false;
 p={c.requested,c.generation,c.receipt};return true;
}
// Policy recovery does not treat missing history as a fresh installation.
// Exact independently retained state required; caller authenticates evidence.
constexpr RESULT recover_policy(const PAW& stored,const PAW& witness,
 bool present,bool independent,bool fresh,PAW& out) noexcept {
 if(!present)return RESULT::HOLD;
 if(static_cast<unsigned>(stored.mode)>1||stored.mode!=witness.mode||
 stored.generation!=witness.generation||stored.last_receipt!=witness.last_receipt||
 (!stored.generation&&(stored.last_receipt||stored.mode!=MODE::OPEN))||
 (stored.generation&&!stored.last_receipt))return RESULT::DENIED;
 if(!independent||!fresh)return RESULT::HOLD;
 out=stored;return RESULT::ELIGIBLE;
}
constexpr bool fixtures() noexcept {
 PAW p{};EVIDENCE e{true,true,true,true,true,true};
 if(p.mode!=MODE::OPEN||admit(p,OP::READ,e)!=RESULT::ELIGIBLE)return false;
 for(unsigned mask=0;mask<64;++mask){
  EVIDENCE x{bool(mask&1),bool(mask&2),bool(mask&4),bool(mask&8),bool(mask&16),bool(mask&32)};
  for(unsigned op=0;op<4;++op){
   auto expected=(mask&7)!=7?RESULT::DENIED:(mask&24)!=24||
   (op!=0&&!(mask&32))?RESULT::HOLD:RESULT::ELIGIBLE;
   if(admit(p,static_cast<OP>(op),x)!=expected)return false;
  }
 }
 if(choose(p,{MODE::CLOSED,1,1,true,true,false}))return false;
 if(!choose(p,{MODE::CLOSED,1,1,true,true,true}))return false;
 for(unsigned op=0;op<4;++op)
  if(admit(p,static_cast<OP>(op),e)!=RESULT::DENIED)return false;
 PAW restored{};
 if(recover_policy(p,p,true,true,true,restored)!=RESULT::ELIGIBLE||
 restored.mode!=MODE::CLOSED)return false;
 if(recover_policy(p,p,false,true,true,restored)!=RESULT::HOLD||
 restored.mode!=MODE::CLOSED)return false;
 if(choose(p,{MODE::OPEN,1,2,true,true,true}))return false;
 return choose(p,{MODE::OPEN,2,2,true,true,true})&&admit(p,OP::READ,e)==RESULT::ELIGIBLE;
}
}
// Reference policy only: no live database, network, ACL or filesystem change.
