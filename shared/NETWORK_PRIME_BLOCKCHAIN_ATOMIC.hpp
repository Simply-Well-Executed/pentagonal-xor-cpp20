// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_BLOCKCHAIN.hpp"
#include "NETWORK_PRIME_ATOMIC_CONFLICT.hpp"
namespace SWE::NETWORK_PRIME::BLOCKCHAIN::ATOMIC_V2 {
namespace A=PRECISION::ATOMIC;
using O=PRECISION::OUTCOME;
struct BLOCK {
    A::RUN_SCOPE scope{};
    unsigned ordinal{},count{};
    A::BINDING entries[WIDTH]{};
    DIGEST previous{};
};
struct BYTES { B data[390]{}; };
constexpr void PUT(BYTES& b,unsigned& at,U x,unsigned n) noexcept {
    for(unsigned i=0;i<n;++i)b.data[at++]=B(x>>(8*i));
}
constexpr bool VALID(const BLOCK& b) noexcept {
    if(!A::VALID(b.scope)||b.ordinal>=BLOCKS)return false;
    unsigned remain=COUNT-b.ordinal*WIDTH;
    if(b.count!=(remain<WIDTH?remain:WIDTH)||
       (b.ordinal==0)==NONZERO(b.previous))return false;
    for(unsigned i=0;i<WIDTH;++i){
        const auto& e=b.entries[i];
        if(i>=b.count&&e.valid)return false;
        if(e.valid&&(!A::VALID_RECORD(e.record)||
           !A::SAME_SCOPE(e.record.scope,b.scope)||
           e.record.fixture!=b.ordinal*WIDTH+i))return false;
    }
    return true;
}
// Fixed encoding: 3 domain/version, 40 scope, 8 ordinal/count,
// 32 previous, five 61-byte slots, two reserved zero bytes.
// Pending slots encode zero; they do not assert executed occurrences.
constexpr BYTES ENCODE(const BLOCK& b) noexcept {
    BYTES out{};unsigned at=0;
    out.data[at++]='B';out.data[at++]='C';out.data[at++]=2;
    PUT(out,at,b.scope.issuer,8);PUT(out,at,b.scope.stream,8);
    PUT(out,at,b.scope.protocol,8);PUT(out,at,b.scope.revision,8);
    PUT(out,at,b.scope.environment,8);
    PUT(out,at,b.ordinal,4);PUT(out,at,b.count,4);
    for(auto v:b.previous.bytes)out.data[at++]=v;
    for(const auto& e:b.entries){
        if(!e.valid){at+=61;continue;}
        const auto& r=e.record;
        out.data[at++]=1;
        PUT(out,at,r.identity.issuer,8);PUT(out,at,r.identity.stream,8);
        PUT(out,at,r.identity.sequence,8);
        PUT(out,at,r.scope.protocol,8);PUT(out,at,r.scope.revision,8);
        PUT(out,at,r.scope.environment,8);
        PUT(out,at,r.fixture,4);out.data[at++]=B(r.outcome);
        at+=7;
    }
    return out;
}
struct RECORD { BLOCK block{}; DIGEST commitment{}; };
template<unsigned N> constexpr BLOCK PREPARE(const A::CUSTODY<N>& custody,
    A::RUN_SCOPE scope,unsigned ordinal,DIGEST previous) noexcept {
    BLOCK b{};b.scope=scope;b.ordinal=ordinal;b.previous=previous;
    if(ordinal>=BLOCKS)return b;
    unsigned remain=COUNT-ordinal*WIDTH;b.count=remain<WIDTH?remain:WIDTH;
    for(unsigned i=0;i<custody.SIZE();++i){
        const auto& r=*custody.AT(i);
        if(A::SAME_SCOPE(r.scope,scope)&&r.fixture/WIDTH==ordinal)
            b.entries[r.fixture%WIDTH]={r,true};
    }
    return b;
}
template<class HASH> constexpr bool VERIFY_CHAIN(const RECORD (&records)[BLOCKS],
    A::RUN_SCOPE scope,DIGEST tip,HASH hash) noexcept {
    if(!A::VALID(scope)||!NONZERO(tip))return false;
    DIGEST prior{};
    for(unsigned i=0;i<BLOCKS;++i){
        const auto& r=records[i];
        if(!VALID(r.block)||!A::SAME_SCOPE(r.block.scope,scope)||
           r.block.ordinal!=i||!SAME(r.block.previous,prior)||
           !NONZERO(r.commitment)||!SAME(hash(ENCODE(r.block)),r.commitment))return false;
        prior=r.commitment;
    }
    return SAME(prior,tip);
}
constexpr bool FIXTURE() noexcept {
    constexpr A::RUN_SCOPE s{1,2,3,4,5};
    A::CUSTODY<2> c{};
    if(c.APPEND(A::BIND(s,0,O::FAIL).record)!=A::ADMISSION::APPENDED)return false;
    const auto b=PREPARE(c,s,0,{});
    if(!VALID(b)||!b.entries[0].valid||b.entries[1].valid||
       ENCODE(b).data[2]!=2)return false;
    auto changed=b;changed.entries[0].record.outcome=O::PASS;
    const auto x=ENCODE(b),y=ENCODE(changed);
    bool differs=false;
    for(unsigned i=0;i<390;++i)if(x.data[i]!=y.data[i])differs=true;
    changed=b;++changed.entries[0].record.identity.sequence;
    return differs&&!VALID(changed)&&!VALID(PREPARE(c,s,17,{}));
}
static_assert(FIXTURE());
inline constexpr bool CRYPTO_QUALIFIED=false;
}
