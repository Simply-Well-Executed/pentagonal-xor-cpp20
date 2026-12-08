// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_ATOMIC.hpp"
namespace SWE::NETWORK_PRIME::PRECISION::ATOMIC {
constexpr bool SAME_SCOPE(RUN_SCOPE a,RUN_SCOPE b) noexcept {
    return a.issuer==b.issuer&&a.stream==b.stream&&a.protocol==b.protocol&&
        a.revision==b.revision&&a.environment==b.environment;
}
constexpr bool VALID_RECORD(const RECORD& r) noexcept {
    const auto b=BIND(r.scope,r.fixture,r.outcome);
    return b.valid&&A::SAME(b.record.identity,r.identity);
}
constexpr bool EXACT_RECORD(const RECORD& a,const RECORD& b) noexcept {
    return VALID_RECORD(a)&&VALID_RECORD(b)&&A::SAME(a.identity,b.identity)&&
        SAME_SCOPE(a.scope,b.scope)&&a.fixture==b.fixture&&a.outcome==b.outcome;
}
using ADMISSION=A::RESULT;
template<unsigned N> requires(N>0)
class CUSTODY final {
    RECORD records_[N]{};
    unsigned size_{};
public:
    constexpr CUSTODY() noexcept=default;
    CUSTODY(const CUSTODY&)=delete;
    CUSTODY& operator=(const CUSTODY&)=delete;
    constexpr unsigned SIZE() const noexcept {return size_;}
    constexpr const RECORD* AT(unsigned i) const noexcept {
        return i<size_?&records_[i]:nullptr;
    }
    // Caller serialized; original records never overwritten.
    constexpr ADMISSION APPEND(const RECORD& r) noexcept {
        if(!VALID_RECORD(r))return ADMISSION::HOLD;
        for(unsigned i=0;i<size_;++i){
            const auto& old=records_[i];
            if(A::SAME(old.identity,r.identity))
                return EXACT_RECORD(old,r)?ADMISSION::REPLAY:ADMISSION::CONFLICT;
            // A run stream must not change protocol, revision or environment,
            // even when the submitted fixture sequence has not been seen.
            if(old.identity.issuer==r.identity.issuer&&old.identity.stream==r.identity.stream&&
               !SAME_SCOPE(old.scope,r.scope))return ADMISSION::CONFLICT;
        }
        if(size_==N)return ADMISSION::FULL;
        records_[size_++]=r;
        return ADMISSION::APPENDED;
    }
};
constexpr bool CONFLICT_FIXTURE() noexcept {
    constexpr RUN_SCOPE s{1,2,3,4,5};
    const auto original=BIND(s,0,OUTCOME::FAIL).record;
    CUSTODY<2> c{};
    if(c.APPEND(original)!=ADMISSION::APPENDED||
       c.APPEND(original)!=ADMISSION::REPLAY)return false;
    auto changed=original;changed.outcome=OUTCOME::PASS;
    if(c.APPEND(changed)!=ADMISSION::CONFLICT)return false;
    changed=original;++changed.scope.protocol;
    if(c.APPEND(changed)!=ADMISSION::CONFLICT)return false;
    changed=original;++changed.scope.revision;
    if(c.APPEND(changed)!=ADMISSION::CONFLICT)return false;
    changed=original;++changed.scope.environment;
    if(c.APPEND(changed)!=ADMISSION::CONFLICT)return false;
    if(c.APPEND(BIND(changed.scope,1,OUTCOME::PASS).record)!=ADMISSION::CONFLICT)return false;
    changed=original;++changed.identity.sequence;
    if(c.APPEND(changed)!=ADMISSION::HOLD)return false;
    if(c.SIZE()!=1||!EXACT_RECORD(*c.AT(0),original))return false;
    const auto second=BIND(s,1,OUTCOME::PASS).record;
    if(c.APPEND(second)!=ADMISSION::APPENDED||
       c.APPEND(BIND(s,2,OUTCOME::PASS).record)!=ADMISSION::FULL||
       c.APPEND(original)!=ADMISSION::REPLAY||
       c.APPEND(BIND(s,0,OUTCOME::PASS).record)!=ADMISSION::CONFLICT)return false;
    return c.SIZE()==2&&EXACT_RECORD(*c.AT(0),original)&&EXACT_RECORD(*c.AT(1),second);
}
static_assert(CONFLICT_FIXTURE());
}
