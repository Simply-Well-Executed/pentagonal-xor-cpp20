// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE_LOT21_WAL.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT21 {
namespace NATIVE {
enum class STATUS { HOLD,INVALID,CONFLICT,IO_FAILED,COMMITTED };
STATUS publish(const wchar_t* dir,const RECORD& r) noexcept;
OBSERVED observe(const wchar_t* dir,const RECORD& r,KIND kind) noexcept;
}
enum class SUBMISSION { HOLD,INVALID,INTENT_NOT_COMMITTED,RESULT_NOT_COMMITTED,RECORDED };
struct OUTCOME {SUBMISSION state=SUBMISSION::HOLD;W::RECEIPT receipt{};};
// Backend contracts: persist_new returns true ONLY for a newly created,
// flushed and read-back record. Existing intent is never a fresh permit.
// send performs at most one external attempt; no retries here.
// Caller owns serialized access and a stable private journal directory.
template<class STORE,class SENDER> OUTCOME execute(STORE& store,SENDER& sender,
 const R::TARGET& target,const R::INTENT& intent,W::HANDOFF& handoff,
 const L::DOCUMENT& document) noexcept {
 RECORD initial{};
 if(!prepare(target,intent,handoff,document,initial))return {SUBMISSION::INVALID,{}};
 // Freeze destination and payload before publishing intent.
 const R::TARGET frozen{initial.printer,true,true};
 const L::DOCUMENT payload=document;
 if(!R::matches(initial.intent,handoff,payload))return {SUBMISSION::INVALID,{}};
 if(!store.persist_new(initial))return {SUBMISSION::INTENT_NOT_COMMITTED,{}};
 R::ATTEMPT attempt{};
 const auto receipt=sender.send(attempt,frozen,initial.intent,handoff,payload);
 RECORD result=initial;result.kind=KIND::RESULT;result.receipt=receipt;
 if(!attempt.consumed()||!handoff.closed||!same(receipt.request,handoff.receipt.request)||
 receipt.job!=handoff.receipt.job||receipt.bytes!=handoff.receipt.bytes||
 receipt.result!=handoff.receipt.result||!valid_record(result))
  return {SUBMISSION::RESULT_NOT_COMMITTED,receipt};
 if(!store.persist_new(result))return {SUBMISSION::RESULT_NOT_COMMITTED,receipt};
 return {SUBMISSION::RECORDED,receipt};
}
namespace NATIVE {
struct MEMBER {U node{};const wchar_t* directory{};};
// Fixed ordered membership, primary at index zero. Private distinct local stores.
OUTCOME submit_replicated(const MEMBER* members,unsigned count,const R::TARGET& target,
 const R::INTENT& intent,W::HANDOFF& handoff,const L::DOCUMENT& document) noexcept;
// Explicit caller invocation; never a recovery or test entry point.
OUTCOME submit_once(const wchar_t* dir,const R::TARGET& target,const R::INTENT& intent,
 W::HANDOFF& handoff,const L::DOCUMENT& document) noexcept;
}
}
