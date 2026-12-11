// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLATINIUM_TREE_HASH.hpp"
#include "GLONASS_COOKING11_T_FUDGEMEAL_WAL.hpp"
#include "THAIZARKEEPERS.hpp"

namespace GLONASS::PLATINIUM::ATOMIC_CUSTODY {
using TREE::U64;
using TREE_HASH::Byte;
inline constexpr bool RELEASE_HOLD=true;
inline constexpr unsigned SIZE=216;
enum class STATUS:unsigned char { HOLD,REJECTED,VERIFIED,RECOVERABLE,ACKNOWLEDGED };
struct RECORD {
 U64 lineage{},transaction{},revision{};
 char commits[4][41]{};
 char roots[4][41]{};
 U64 counts[4]{};
};
struct WIRE { Byte bytes[SIZE]{}; };
constexpr bool valid(const RECORD&r) noexcept {
 if(!r.lineage||!r.transaction||!r.revision)return false;
 for(unsigned i=0;i<4;++i)
 if(!TREE::oid(r.commits[i])||!TREE::oid(r.roots[i]))return false;
 return true;
}
constexpr void put64(WIRE&w,unsigned& p,U64 n) noexcept {
 for(unsigned i=0;i<8;++i)w.bytes[p++]=static_cast<Byte>(n>>(56-8*i));
}
constexpr U64 get64(const WIRE&w,unsigned& p) noexcept {
 U64 n=0;for(unsigned i=0;i<8;++i)n=(n<<8)|w.bytes[p++];return n;
}
constexpr void put_oid(WIRE&w,unsigned&p,const char*s) noexcept {
 for(unsigned i=0;i<40;i+=2)w.bytes[p++]=static_cast<Byte>(16*FRESH_GitBlob::nibble(s[i])+FRESH_GitBlob::nibble(s[i+1]));
}
constexpr void get_oid(const WIRE&w,unsigned&p,char(&s)[41]) noexcept {
 constexpr char hex[]="0123456789abcdef";
 for(unsigned i=0;i<40;i+=2){Byte b=w.bytes[p++];s[i]=hex[b>>4];s[i+1]=hex[b&15];}s[40]=0;
}
constexpr bool encode(const RECORD&r,WIRE&out) noexcept {
 if(!valid(r))return false;
 WIRE w{};unsigned p=0;
 put64(w,p,r.lineage);put64(w,p,r.transaction);put64(w,p,r.revision);
 for(unsigned i=0;i<4;++i){put_oid(w,p,r.commits[i]);put_oid(w,p,r.roots[i]);put64(w,p,r.counts[i]);}
 if(p!=SIZE)return false;out=w;return true;
}
constexpr bool decode(const WIRE&w,RECORD&out) noexcept {
 RECORD r{};unsigned p=0;
 r.lineage=get64(w,p);r.transaction=get64(w,p);r.revision=get64(w,p);
 for(unsigned i=0;i<4;++i){get_oid(w,p,r.commits[i]);get_oid(w,p,r.roots[i]);r.counts[i]=get64(w,p);}
 if(p!=SIZE||!valid(r))return false;out=r;return true;
}
constexpr bool same(const WIRE&a,const WIRE&b) noexcept {
 for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;
}
// MEMORYGON specialization: exact prefix, no truncation or resynchronization.
constexpr STATUS MEMORYGON_PREFIX(const Byte* observed,U64 n,const WIRE& expected) noexcept {
 if((!observed&&n)||n>SIZE)return STATUS::REJECTED;
 for(U64 i=0;i<n;++i)if(observed[i]!=expected.bytes[i])return STATUS::REJECTED;
 return n==SIZE?STATUS::VERIFIED:STATUS::HOLD;
}
// Bind actual snapshots to ordered Z/H/B/U roots and counts. Commit
// ancestry and leaf authentication must be independently supplied.
template<U64 N,class EVIDENCE>
constexpr STATUS PLATINIUM_VERIFY(const RECORD&r,const TREE::SNAPSHOT(&s)[4],U64(&workspace)[N],const EVIDENCE&e) noexcept {
 if(!valid(r))return STATUS::REJECTED;
 for(unsigned i=0;i<4;++i){
 if(!TREE::eq(r.roots[i],s[i].root)||r.counts[i]!=s[i].count||
 !TREE_HASH::verify(s[i],workspace,e)||!e.commit_tree(r.commits[i],r.roots[i]))return STATUS::REJECTED;
 }
 if(!e.ancestry(r.commits)||!TREE::forward(s[0],s[1],s[2],s[3])||
 !TREE::reverse(s[0],s[1],s[2],s[3])||!TREE::reverse(s[0],s[2],s[1],s[3]))return STATUS::REJECTED;
 return STATUS::VERIFIED;
}
// FUDGEMEAL specialization: intent must precede publication. Backend
// contract is ordered durable write/flush/readback, not caller booleans.
// No acknowledgement on a prior existing record or incomplete operation.
template<U64 N,class EVIDENCE,class STORE>
STATUS COMMIT(const RECORD&r,const TREE::SNAPSHOT(&s)[4],U64(&workspace)[N],const EVIDENCE&e,STORE&store) noexcept {
 if(PLATINIUM_VERIFY(r,s,workspace,e)!=STATUS::VERIFIED)return STATUS::REJECTED;
 WIRE w{},check{};if(!encode(r,w))return STATUS::REJECTED;
 if(!store.begin(r.lineage,r.transaction))return STATUS::HOLD;
 STATUS result=STATUS::HOLD;
 if(store.write_intent(w)&&store.read_intent(check)&&same(w,check)&&
 store.write_state(w)&&store.read_state(check)&&same(w,check))
 result=STATUS::ACKNOWLEDGED;
 if(!store.end())return STATUS::HOLD;
 return result;
}
// Recovery is evidence of persisted bytes, not a fresh write/flush receipt.
template<class STORE> STATUS RECOVER(const RECORD&r,STORE&store) noexcept {
 WIRE expected{},intent{},state{};
 if(!encode(r,expected))return STATUS::REJECTED;
 if(!store.begin(r.lineage,r.transaction))return STATUS::HOLD;
 STATUS result=STATUS::HOLD;
 if(store.read_intent(intent)){
 if(!same(expected,intent))result=STATUS::REJECTED;
 else if(store.read_state(state))result=same(expected,state)?STATUS::RECOVERABLE:STATUS::REJECTED;
 }
 if(!store.end())return STATUS::HOLD;
 return result;
}
static_assert(SIZE==24+4*(20+20+8));
}
