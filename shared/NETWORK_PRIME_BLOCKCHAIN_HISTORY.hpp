// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_BLOCKCHAIN_VALIDATION.hpp"
namespace SWE::NETWORK_PRIME::BLOCKCHAIN::ATOMIC_V2::HISTORY {
enum class RESULT:unsigned char { HOLD, APPENDED, REPLAY, CONFLICT, FULL };
// One frozen run, bounded 17-block history. Caller serialized.
// No durable commit or external consensus implied.
class JOURNAL final {
    const A::RUN_SCOPE scope_;
    RECORD records_[BLOCKS]{};
    unsigned count_{};
public:
    constexpr explicit JOURNAL(A::RUN_SCOPE scope) noexcept:scope_(scope){}
    JOURNAL(const JOURNAL&)=delete;
    JOURNAL& operator=(const JOURNAL&)=delete;
    constexpr unsigned SIZE() const noexcept {return count_;}
    constexpr DIGEST TIP() const noexcept {return count_?records_[count_-1].commitment:DIGEST{};}
    constexpr const RECORD* AT(unsigned i) const noexcept {return i<count_?&records_[i]:nullptr;}
    template<unsigned N,class HASH>
    constexpr RESULT APPEND(const RECORD& r,const A::CUSTODY<N>& custody,HASH hash) noexcept {
        if(!VALID(r.block)||!A::SAME_SCOPE(r.block.scope,scope_)||
           !NONZERO(r.commitment)||!SAME(hash(ENCODE(r.block)),r.commitment))return RESULT::HOLD;
        const unsigned i=r.block.ordinal;
        if(i<count_){
            const auto& old=records_[i];
            return SAME(old.commitment,r.commitment)&&
                VALIDATION::EQUAL_BYTES(ENCODE(old.block),ENCODE(r.block))?
                RESULT::REPLAY:RESULT::CONFLICT;
        }
        if(count_==BLOCKS)return RESULT::FULL;
        if(i!=count_||!SAME(r.block.previous,TIP()))return RESULT::HOLD;
        for(unsigned j=0;j<custody.SIZE();++j){
            const auto& item=*custody.AT(j);
            if(item.identity.issuer==scope_.issuer&&item.identity.stream==scope_.stream&&
               !A::SAME_SCOPE(item.scope,scope_))return RESULT::HOLD;
        }
        const auto expected=PREPARE(custody,scope_,i,TIP());
        if(!VALID(expected)||!VALIDATION::EQUAL_BYTES(ENCODE(expected),ENCODE(r.block)))return RESULT::HOLD;
        // Reconcile the previously admitted prefix too. A changing custody
        // snapshot must not silently complete or replace a committed slot.
        for(unsigned j=0;j<count_;++j){
            const auto prior=PREPARE(custody,scope_,j,records_[j].block.previous);
            if(!VALIDATION::EQUAL_BYTES(ENCODE(prior),ENCODE(records_[j].block)))return RESULT::HOLD;
        }
        records_[count_++]=r;return RESULT::APPENDED;
    }
    template<unsigned N,class HASH>
    constexpr bool COMPLETE(const A::CUSTODY<N>& custody,DIGEST trusted_tip,HASH hash) const noexcept {
        return count_==BLOCKS&&VALIDATION::VERIFY_CUSTODY(records_,custody,scope_,trusted_tip,hash);
    }
};
inline bool FIXTURE() noexcept {
    constexpr A::RUN_SCOPE s{1,2,3,4,5};
    A::CUSTODY<COUNT> c{};
    for(unsigned i=0;i<COUNT;++i)
        if(c.APPEND(A::BIND(s,i,i%2?O::PASS:O::FAIL).record)!=A::ADMISSION::APPENDED)return false;
    RECORD chain[BLOCKS]{};
    VALIDATION::BUILD_TEST_CHAIN(chain,c,s);
    const VALIDATION::TEST_HASH hash{};
    JOURNAL j(s);
    if(j.APPEND(chain[1],c,hash)!=RESULT::HOLD||j.SIZE()!=0)return false;
    for(unsigned i=0;i<BLOCKS;++i){
        if(j.APPEND(chain[i],c,hash)!=RESULT::APPENDED||j.SIZE()!=i+1)return false;
        if(j.APPEND(chain[i],c,hash)!=RESULT::REPLAY||j.SIZE()!=i+1)return false;
        auto changed=chain[i];
        changed.block.entries[0].record.outcome=
            changed.block.entries[0].record.outcome==O::FAIL?O::PASS:O::FAIL;
        changed.commitment=hash(ENCODE(changed.block));
        if(j.APPEND(changed,c,hash)!=RESULT::CONFLICT||j.SIZE()!=i+1||
           !VALIDATION::EQUAL_BYTES(ENCODE(j.AT(i)->block),ENCODE(chain[i].block)))return false;
    }
    if(!j.COMPLETE(c,chain[BLOCKS-1].commitment,hash)||j.COMPLETE(c,{},hash))return false;
    A::CUSTODY<COUNT> partial{};
    for(unsigned i=1;i<COUNT;++i)
        if(partial.APPEND(*c.AT(i))!=A::ADMISSION::APPENDED)return false;
    RECORD omitted[BLOCKS]{};
    VALIDATION::BUILD_TEST_CHAIN(omitted,partial,s);
    JOURNAL k(s);
    if(k.APPEND(omitted[0],partial,hash)!=RESULT::APPENDED)return false;
    if(partial.APPEND(*c.AT(0))!=A::ADMISSION::APPENDED)return false;
    return k.APPEND(omitted[1],partial,hash)==RESULT::HOLD&&k.SIZE()==1;
}
}
