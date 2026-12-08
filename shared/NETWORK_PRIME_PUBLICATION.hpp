// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_ATOMIC_CONFLICT.hpp"
namespace SWE::NETWORK_PRIME::PUBLICATION {
namespace A=PRECISION::ATOMIC;
// Evidence handles, not self-authenticating proof. No storage or OS adapter.
struct RECEIPT {
    A::RUN_SCOPE scope{};
    A::U build{},tests{},journal{},flush{},reopen{},crash_recovery{},review{};
    bool native_msvc{},all_tests_pass{},exact_replay{},no_partial_commit{};
};
enum class STATUS:unsigned char { HOLD, REVIEW_READY };
constexpr STATUS REVIEW(const RECEIPT& r,A::RUN_SCOPE expected) noexcept {
    if(!A::VALID(expected)||!A::SAME_SCOPE(r.scope,expected)||
       !r.build||!r.tests||!r.journal||!r.flush||!r.reopen||
       !r.crash_recovery||!r.review||!r.native_msvc||!r.all_tests_pass||
       !r.exact_replay||!r.no_partial_commit)return STATUS::HOLD;
    const A::U ids[]={r.build,r.tests,r.journal,r.flush,r.reopen,r.crash_recovery,r.review};
    for(unsigned i=0;i<7;++i)for(unsigned j=0;j<i;++j)
        if(ids[i]==ids[j])return STATUS::HOLD;
    return STATUS::REVIEW_READY;
}
constexpr bool FIXTURE() noexcept {
    constexpr A::RUN_SCOPE s{1,2,3,4,5};
    RECEIPT r{s,10,11,12,13,14,15,16,true,true,true,true};
    if(REVIEW({},s)!=STATUS::HOLD||REVIEW(r,s)!=STATUS::REVIEW_READY)return false;
    auto bad=r;bad.flush=0;
    if(REVIEW(bad,s)!=STATUS::HOLD)return false;
    bad=r;bad.review=bad.build;
    if(REVIEW(bad,s)!=STATUS::HOLD)return false;
    bad=r;bad.scope.revision++;
    if(REVIEW(bad,s)!=STATUS::HOLD)return false;
    bad=r;bad.no_partial_commit=false;
    return REVIEW(bad,s)==STATUS::HOLD;
}
static_assert(FIXTURE());

// Separate evidence dimensions: native HOLD does not erase storage evidence.
// Structural review only, never actual durability certification.
constexpr STATUS STORAGE_REVIEW(const RECEIPT& r,A::RUN_SCOPE expected) noexcept {
    if(!A::VALID(expected)||!A::SAME_SCOPE(r.scope,expected)||
       !r.journal||!r.flush||!r.reopen||!r.crash_recovery||!r.review||
       !r.exact_replay||!r.no_partial_commit)return STATUS::HOLD;
    const A::U ids[]={r.journal,r.flush,r.reopen,r.crash_recovery,r.review};
    for(unsigned i=0;i<5;++i)for(unsigned j=0;j<i;++j)
        if(ids[i]==ids[j])return STATUS::HOLD;
    return STATUS::REVIEW_READY;
}
constexpr bool STORAGE_FIXTURE() noexcept {
    constexpr A::RUN_SCOPE s{1,2,3,4,5};
    RECEIPT r{s,0,0,12,13,14,15,16,false,false,true,true};
    if(STORAGE_REVIEW(r,s)!=STATUS::REVIEW_READY||REVIEW(r,s)!=STATUS::HOLD)return false;
    r.crash_recovery=0;
    return STORAGE_REVIEW(r,s)==STATUS::HOLD;
}
static_assert(STORAGE_FIXTURE());

inline constexpr bool DURABLE_PUBLICATION_QUALIFIED=false;
inline constexpr bool NATIVE_EXECUTION_VERIFIED=false;
}
