// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_BLOCKCHAIN_ATOMIC.hpp"
namespace SWE::NETWORK_PRIME::BLOCKCHAIN::ATOMIC_V2::VALIDATION {
constexpr bool EQUAL_BYTES(const BYTES& a,const BYTES& b) noexcept {
    for(unsigned i=0;i<390;++i)if(a.data[i]!=b.data[i])return false;
    return true;
}
// A valid chain is not necessarily the complete authoritative custody.
// Require exact equality to the independently retained run's records.
template<unsigned N,class HASH> constexpr bool VERIFY_CUSTODY(
    const RECORD (&records)[BLOCKS],const A::CUSTODY<N>& custody,
    A::RUN_SCOPE scope,DIGEST trusted_tip,HASH hash) noexcept {
    if(!VERIFY_CHAIN(records,scope,trusted_tip,hash))return false;
    for(unsigned i=0;i<custody.SIZE();++i){
        const auto& r=*custody.AT(i);
        if(r.identity.issuer==scope.issuer&&r.identity.stream==scope.stream&&
           !A::SAME_SCOPE(r.scope,scope))return false;
    }
    DIGEST prior{};
    for(unsigned i=0;i<BLOCKS;++i){
        const auto expected=PREPARE(custody,scope,i,prior);
        if(!VALID(expected)||!EQUAL_BYTES(ENCODE(expected),ENCODE(records[i].block)))return false;
        prior=records[i].commitment;
    }
    return true;
}
// Test-only deterministic digest: NOT cryptographic, not a SHA-256 provider.
struct TEST_HASH {
    constexpr DIGEST operator()(const BYTES& b) const noexcept {
        DIGEST d{};
        for(unsigned i=0;i<390;++i)
            d.bytes[i%32]=static_cast<B>(d.bytes[i%32]*33u+b.data[i]+i);
        return d;
    }
};
template<unsigned N> constexpr void BUILD_TEST_CHAIN(
    RECORD (&r)[BLOCKS],const A::CUSTODY<N>& c,A::RUN_SCOPE s) noexcept {
    DIGEST prior{};
    for(unsigned i=0;i<BLOCKS;++i){
        r[i].block=PREPARE(c,s,i,prior);
        r[i].commitment=TEST_HASH{}(ENCODE(r[i].block));
        prior=r[i].commitment;
    }
}
inline bool FIXTURE() noexcept {
    constexpr A::RUN_SCOPE s{1,2,3,4,5};
    A::CUSTODY<COUNT> c{};
    for(unsigned i=0;i<COUNT;++i)
        if(c.APPEND(A::BIND(s,i,i%2?O::PASS:O::FAIL).record)!=A::ADMISSION::APPENDED)return false;
    RECORD chain[BLOCKS]{};
    BUILD_TEST_CHAIN(chain,c,s);
    const auto tip=chain[BLOCKS-1].commitment;
    if(!VERIFY_CUSTODY(chain,c,s,tip,TEST_HASH{}))return false;
    if(VERIFY_CUSTODY(chain,c,s,{},TEST_HASH{}))return false;
    auto wrong=s;++wrong.environment;
    if(VERIFY_CUSTODY(chain,c,wrong,tip,TEST_HASH{}))return false;
    for(unsigned i=0;i<BLOCKS;++i){
        auto saved=chain[i];
        chain[i].commitment.bytes[0]^=1;
        if(VERIFY_CUSTODY(chain,c,s,tip,TEST_HASH{}))return false;
        chain[i]=saved;
        chain[i].block.ordinal=BLOCKS;
        if(VERIFY_CUSTODY(chain,c,s,tip,TEST_HASH{}))return false;
        chain[i]=saved;
        chain[i].block.entries[0].record.outcome=
            saved.block.entries[0].record.outcome==O::FAIL?O::PASS:O::FAIL;
        if(VERIFY_CUSTODY(chain,c,s,tip,TEST_HASH{}))return false;
        chain[i]=saved;
    }
    // Even a self-consistent rehashed omission or replacement must fail
    // against authoritative custody, including with its new trusted tip.
    A::CUSTODY<COUNT> altered{};
    for(unsigned i=1;i<COUNT;++i)
        if(altered.APPEND(*c.AT(i))!=A::ADMISSION::APPENDED)return false;
    BUILD_TEST_CHAIN(chain,altered,s);
    const auto omitted_tip=chain[BLOCKS-1].commitment;
    if(!VERIFY_CHAIN(chain,s,omitted_tip,TEST_HASH{})||
       VERIFY_CUSTODY(chain,c,s,omitted_tip,TEST_HASH{}))return false;
    if(altered.APPEND(A::BIND(s,0,O::PASS).record)!=A::ADMISSION::APPENDED)return false;
    BUILD_TEST_CHAIN(chain,altered,s);
    const auto changed_tip=chain[BLOCKS-1].commitment;
    return VERIFY_CHAIN(chain,s,changed_tip,TEST_HASH{})&&
        !VERIFY_CUSTODY(chain,c,s,changed_tip,TEST_HASH{});
}
}
