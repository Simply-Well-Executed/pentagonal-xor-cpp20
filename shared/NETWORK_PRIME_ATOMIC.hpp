// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_PRECISION.hpp"
#include "atomic_bond_custody.hpp"

namespace SWE::NETWORK_PRIME::PRECISION::ATOMIC {
namespace A=swe::atomic_bond_custody;
using U=A::U64;
using ID=A::ID;
// External registry must allocate issuer/stream per run and bind source,
// protocol, environment and custody handles to complete canonical records.
struct RUN_SCOPE {
    U issuer{},stream{},protocol{},revision{},environment{};
};
constexpr bool VALID(RUN_SCOPE s) noexcept {
    return s.issuer&&s.stream&&s.protocol&&s.revision&&s.environment;
}
struct RECORD {
    ID identity{};
    RUN_SCOPE scope{};
    unsigned fixture{};
    OUTCOME outcome=OUTCOME::NOT_EXECUTED;
};
struct BINDING { RECORD record{}; bool valid{}; };
constexpr BINDING BIND(RUN_SCOPE s,unsigned fixture,OUTCOME outcome) noexcept {
    if(!VALID(s)||fixture>=G::COUNT||
       (outcome!=OUTCOME::PASS&&outcome!=OUTCOME::FAIL))return {};
    const ID id{s.issuer,s.stream,U(fixture)+1};
    return {{id,s,fixture,outcome},A::VALID(id)};
}
struct SNAPSHOT {
    RUN_SCOPE scope{};
    BINDING entries[G::COUNT]{};
    unsigned bound{};
    bool valid{};
};
// Derived identity view of one supplied outcome ledger; pending slots
// have no occurrence identity. No second execution and no outcome mutation.
constexpr SNAPSHOT CAPTURE(const LEDGER& ledger,RUN_SCOPE scope) noexcept {
    SNAPSHOT s{};s.scope=scope;
    if(!VALID(scope)||!ledger.SUMMARY().valid)return s;
    for(unsigned i=0;i<G::COUNT;++i){
        const auto o=ledger.AT(i);
        if(o==OUTCOME::NOT_EXECUTED)continue;
        s.entries[i]=BIND(scope,i,o);
        if(!s.entries[i].valid)return s;
        ++s.bound;
    }
    s.valid=true;return s;
}
constexpr bool FIXTURE() noexcept {
    constexpr RUN_SCOPE scope{1,2,3,4,5};
    LEDGER l{};
    if(!l.RECORD(0,OUTCOME::FAIL)||!l.RECORD(81,OUTCOME::PASS))return false;
    const auto s=CAPTURE(l,scope);
    if(!s.valid||s.bound!=2||s.entries[1].valid||
       s.entries[0].record.outcome!=OUTCOME::FAIL||
       s.entries[81].record.outcome!=OUTCOME::PASS||
       s.entries[0].record.identity.sequence!=1||
       s.entries[81].record.identity.sequence!=82||
       CAPTURE(l,{}).valid||BIND(scope,82,OUTCOME::PASS).valid||
       BIND(scope,1,OUTCOME::NOT_EXECUTED).valid)return false;
    LEDGER all{};
    for(unsigned i=0;i<G::COUNT;++i)
        if(!all.RECORD(i,i%2?OUTCOME::PASS:OUTCOME::FAIL))return false;
    const auto full=CAPTURE(all,scope);
    if(!full.valid||full.bound!=G::COUNT)return false;
    for(unsigned i=0;i<G::COUNT;++i){
        const auto& r=full.entries[i].record;
        if(!full.entries[i].valid||r.identity.issuer!=scope.issuer||
           r.identity.stream!=scope.stream||r.identity.sequence!=U(i)+1||
           r.fixture!=i||r.outcome!=all.AT(i)||r.scope.protocol!=scope.protocol||
           r.scope.revision!=scope.revision||r.scope.environment!=scope.environment)return false;
    }
    return true;
}
static_assert(FIXTURE());
inline constexpr bool REGISTRY_VERIFIED=false;
}
