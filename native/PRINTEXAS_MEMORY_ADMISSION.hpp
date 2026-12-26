// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_REGENERON.hpp"
namespace PRINTEXAS::MEMORY_ADMISSION {
using U=unsigned long long;
inline constexpr U PAGE=4096,LIMIT=4ULL*1024*1024*1024;
constexpr bool charge(U requested,U& out) noexcept {
 if(!requested||requested>LIMIT)return false;
 out=(requested+PAGE-1)/PAGE*PAGE;return true;
}
// One shared ledger for participating components, externally owned.
// Baseline, stack and SDK allocation allowances must also be charged.
// No claim that uninstrumented allocations obey this ledger.
class BUDGET {
 SRWLOCK lock_=SRWLOCK_INIT;U used_{};
 const U ceiling_=LIMIT;
 BUDGET(const BUDGET&)=delete;BUDGET& operator=(const BUDGET&)=delete;
public:
 BUDGET()=default;
 // An explicit lower host allowance is immutable and page-aligned.
 // Invalid configurations fail closed instead of reverting to 4 GiB.
 explicit BUDGET(U ceiling) noexcept:ceiling_(ceiling&&ceiling<=LIMIT&&ceiling%PAGE==0?ceiling:0){}
 U ceiling() const noexcept{return ceiling_;}
 class LEASE {
  friend class BUDGET;BUDGET* owner_{};U bytes_{};
 public:
  LEASE()=default;LEASE(const LEASE&)=delete;LEASE& operator=(const LEASE&)=delete;
  ~LEASE(){release();}
  void release() noexcept {
   if(!owner_)return;BUDGET* b=owner_;AcquireSRWLockExclusive(&b->lock_);
   b->used_-=bytes_;owner_=nullptr;bytes_=0;ReleaseSRWLockExclusive(&b->lock_);
  }
  U charged()const noexcept{return bytes_;}
 };
 bool reserve(U requested,LEASE& out) noexcept {
  // A lease belongs to one serialized caller; independent leases may
  // contend for this ledger. The ledger must outlive every lease.
  U rounded{};if(out.owner_||!ceiling_||!charge(requested,rounded))return false;
  AcquireSRWLockExclusive(&lock_);
  bool ok=used_<=ceiling_&&rounded<=ceiling_-used_;
  if(ok){used_+=rounded;out.owner_=this;out.bytes_=rounded;}
  ReleaseSRWLockExclusive(&lock_);return ok;
 }
 U used() noexcept {AcquireSRWLockShared(&lock_);U n=used_;ReleaseSRWLockShared(&lock_);return n;}
};
// Budget must outlive admitted object. Scratch allowance caller supplied;
// it is not a measured bound on Windows SDK allocations.
class ADMITTED_JOURNAL {
 BUDGET::LEASE lease_{};GOLDILOCKS::REGENERON::JOURNAL* journal_{};
public:
 ADMITTED_JOURNAL()=default;ADMITTED_JOURNAL(const ADMITTED_JOURNAL&)=delete;
 ADMITTED_JOURNAL& operator=(const ADMITTED_JOURNAL&)=delete;
 ~ADMITTED_JOURNAL(){delete journal_;}
 bool create(BUDGET& b,U scratch) noexcept {
  constexpr U object=sizeof(GOLDILOCKS::REGENERON::JOURNAL);
  if(journal_||!scratch||scratch>LIMIT-object||!b.reserve(object+scratch,lease_))return false;
  try{journal_=new GOLDILOCKS::REGENERON::JOURNAL;}catch(...){lease_.release();return false;}
  return true;
 }
 GOLDILOCKS::REGENERON::JOURNAL* get() noexcept{return journal_;}
};
inline constexpr bool RELEASE_HOLD=true;
}
