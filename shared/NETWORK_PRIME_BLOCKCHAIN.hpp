// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_PRECISION.hpp"
namespace SWE::NETWORK_PRIME::BLOCKCHAIN {
namespace P=PRECISION;
using U=unsigned long long;
using B=unsigned char;
inline constexpr unsigned WIDTH=5, COUNT=P::G::COUNT, BLOCKS=(COUNT+WIDTH-1)/WIDTH;
struct DIGEST { B bytes[32]{}; };
constexpr bool SAME(DIGEST a,DIGEST b) noexcept {
    for(unsigned i=0;i<32;++i)if(a.bytes[i]!=b.bytes[i])return false;
    return true;
}
constexpr bool NONZERO(DIGEST d) noexcept {return !SAME(d,{});}
struct BLOCK {
    U run;
    unsigned ordinal,count;
    P::OUTCOME outcomes[WIDTH];
    DIGEST previous;
};
// Canonical 59-byte input: domain/version, run LE64, ordinal/count LE32,
// five outcome bytes, previous digest. No native object layout serialization.
struct BYTES { B data[59]{}; };
constexpr BYTES ENCODE(const BLOCK& b) noexcept {
    BYTES x{};x.data[0]='B';x.data[1]='C';x.data[2]=1;
    for(unsigned i=0;i<8;++i)x.data[3+i]=B(b.run>>(8*i));
    for(unsigned i=0;i<4;++i){
        x.data[11+i]=B(b.ordinal>>(8*i));x.data[15+i]=B(b.count>>(8*i));
    }
    for(unsigned i=0;i<WIDTH;++i)x.data[19+i]=B(b.outcomes[i]);
    for(unsigned i=0;i<32;++i)x.data[24+i]=b.previous.bytes[i];
    // Last three bytes reserved, zero. Version 1 encoding is frozen.
    return x;
}
constexpr bool VALID(const BLOCK& b) noexcept {
    if(!b.run||b.ordinal>=BLOCKS)return false;
    const unsigned remaining=COUNT-b.ordinal*WIDTH;
    if(b.count!=(remaining<WIDTH?remaining:WIDTH))return false;
    if((b.ordinal==0)==NONZERO(b.previous))return false;
    for(unsigned i=0;i<WIDTH;++i){
        const auto o=b.outcomes[i];
        if(i<b.count){if(o!=P::OUTCOME::PASS&&o!=P::OUTCOME::FAIL&&o!=P::OUTCOME::NOT_EXECUTED)return false;}
        else if(o!=P::OUTCOME::NOT_EXECUTED)return false;
    }
    return true;
}
// Provider contract: externally qualified SHA-256, no implementation or
// network dependency supplied here. No mining, wallet or currency operation.
struct RECORD { BLOCK block; DIGEST commitment; };
template<class HASH> constexpr bool VERIFY(const RECORD& r,HASH hash) noexcept {
    return VALID(r.block)&&NONZERO(r.commitment)&&SAME(hash(ENCODE(r.block)),r.commitment);
}
template<class HASH> constexpr bool REPLAY(const RECORD (&records)[BLOCKS],U run,
    DIGEST trusted_tip,HASH hash,P::LEDGER& out) noexcept {
    if(!run||!NONZERO(trusted_tip))return false;
    P::LEDGER candidate{};DIGEST prior{};
    for(unsigned i=0;i<BLOCKS;++i){
        const auto& r=records[i];
        if(r.block.run!=run||r.block.ordinal!=i||!SAME(r.block.previous,prior)||!VERIFY(r,hash))return false;
        for(unsigned j=0;j<r.block.count;++j){
            const auto o=r.block.outcomes[j];
            if(o!=P::OUTCOME::NOT_EXECUTED&&!candidate.RECORD(i*WIDTH+j,o))return false;
        }
        prior=r.commitment;
    }
    if(!SAME(prior,trusted_tip))return false;
    // Do not replace an existing ledger, even after successful verification.
    if(out.SUMMARY().pending!=COUNT)return false;
    out=candidate;return true;
}
constexpr BLOCK PREPARE(const P::LEDGER& l,U run,unsigned ordinal,DIGEST previous) noexcept {
    BLOCK b{run,ordinal,0,{},previous};
    if(ordinal>=BLOCKS)return b;
    const unsigned remain=COUNT-ordinal*WIDTH;b.count=remain<WIDTH?remain:WIDTH;
    for(unsigned i=0;i<b.count;++i)b.outcomes[i]=l.AT(ordinal*WIDTH+i);
    return b;
}
static_assert(BLOCKS==17);
static_assert(VALID(PREPARE(P::LEDGER{},1,0,{})));
static_assert(!VALID(PREPARE(P::LEDGER{},1,17,{})));
static_assert(ENCODE(PREPARE(P::LEDGER{},1,0,{})).data[3]==1);
inline constexpr bool CRYPTO_PROVIDER_QUALIFIED=false;
inline constexpr bool DURABLE_STORAGE_ESTABLISHED=false;
inline constexpr bool EXTERNAL_NETWORK_ENABLED=false;
}
