// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_ALLOCATOR.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE {
enum class WRITEBACK {HOLD,INVALID,CONFLICT,INTENT_UNCERTAIN,DATA_UNCERTAIN,COMMIT_UNCERTAIN,OBSERVED};
struct BLOCK {F::Byte bytes[W::PAGE_BYTES]{};};
constexpr bool build_block(const RECORD& r,const F::FRAME& f,BLOCK& out) noexcept {
 if(r.kind!=KIND::INTENT||!valid_record(r)||!W::within(r.page.offset,W::PAGE_BYTES)||
 f.size!=r.page.extent)return false;
 F::VALUE v{};
 if(F::decode(f.bytes,f.size,{r.page.key.datum,r.page.key.revision},&r.page.seal,v)!=STATUS::READY)return false;
 BLOCK b{};for(U j=0;j<f.size;++j)b.bytes[j]=f.bytes[j];
 out=b;return true;
}
constexpr bool equal_block(const BLOCK& a,const BLOCK& b) noexcept {
 for(U j=0;j<W::PAGE_BYTES;++j)if(a.bytes[j]!=b.bytes[j])return false;
 return true;
}
// Store is an explicit backend contract, not a durability assertion.
// Caller owns exclusive access and has reconciled the entire journal,
// including unresolved intents. Fresh journal sequence is mandatory.
// Reserve before first side effect; never release on ambiguous failure.
template<class STORE> WRITEBACK writeback(STORE& store,ALLOCATOR& alloc,
 const RECORD& intent,const F::FRAME& frame) noexcept {
 BLOCK block{},observed{};
 if(!build_block(intent,frame,block))return WRITEBACK::INVALID;
 WIRE i{},c{};auto commit=intent;commit.kind=KIND::COMMIT;
 if(!encode(intent,i)||!encode(commit,c))return WRITEBACK::INVALID;
 if(!alloc.reserve(intent.page.offset))return WRITEBACK::CONFLICT;
 if(!store.persist_new(intent,i))return WRITEBACK::INTENT_UNCERTAIN;
 if(!store.write_flush_read(intent.page.offset,block,observed)||
 !equal_block(block,observed))return WRITEBACK::DATA_UNCERTAIN;
 if(!store.persist_new(commit,c))return WRITEBACK::COMMIT_UNCERTAIN;
 return WRITEBACK::OBSERVED;
}
inline constexpr bool NATIVE_QUALIFIED=false;
}
