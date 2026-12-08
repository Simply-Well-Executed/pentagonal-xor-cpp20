// SPDX-License-Identifier: 0BSD
#pragma once
#include "NETWORK_PRIME_GOLDFOLD.hpp"
namespace SWE::NETWORK_PRIME::PRECISION {
namespace G=GOLDFOLD;
enum class OUTCOME:unsigned char { NOT_EXECUTED, PASS, FAIL };
struct COUNTS { unsigned passed,failed,pending; bool valid; };
class LEDGER final {
    OUTCOME entries_[G::COUNT]{};
public:
    constexpr OUTCOME AT(unsigned i) const noexcept {
        return i<G::COUNT?entries_[i]:OUTCOME::NOT_EXECUTED;
    }
    constexpr bool RECORD(unsigned i,OUTCOME outcome) noexcept {
        if(i>=G::COUNT||entries_[i]!=OUTCOME::NOT_EXECUTED||
           (outcome!=OUTCOME::PASS&&outcome!=OUTCOME::FAIL))return false;
        entries_[i]=outcome;return true;
    }
    constexpr COUNTS SUMMARY() const noexcept {
        COUNTS c{0,0,0,true};
        for(auto outcome:entries_){
            switch(outcome){
            case OUTCOME::PASS:++c.passed;break;
            case OUTCOME::FAIL:++c.failed;break;
            case OUTCOME::NOT_EXECUTED:++c.pending;break;
            default:c.valid=false;break;
            }
        }
        return c;
    }
    constexpr bool QUALIFIED() const noexcept {
        const auto c=SUMMARY();
        return c.valid&&c.passed==G::COUNT&&!c.failed&&!c.pending;
    }
};
// New reporting protocol; frozen GOLDFOLD-NETWORK/1 fixtures unchanged.
// Every fixture executes, including those after a failing case.
inline LEDGER RUN() noexcept {
    LEDGER l{};
    for(unsigned start=0;start<G::COUNT;start+=G::WINDOW)
        for(unsigned i=start;i<G::COUNT&&i-start<G::WINDOW;++i)
            l.RECORD(i,G::FIXTURE(i)?OUTCOME::PASS:OUTCOME::FAIL);
    return l;
}
constexpr bool FIXTURE() noexcept {
    LEDGER l{};
    if(l.QUALIFIED()||l.SUMMARY().pending!=G::COUNT)return false;
    if(!l.RECORD(0,OUTCOME::FAIL)||l.RECORD(0,OUTCOME::PASS)||
       l.RECORD(G::COUNT,OUTCOME::PASS)||
       l.RECORD(1,OUTCOME::NOT_EXECUTED)||
       l.RECORD(1,static_cast<OUTCOME>(99)))return false;
    for(unsigned i=1;i<G::COUNT;++i)if(!l.RECORD(i,OUTCOME::PASS))return false;
    const auto c=l.SUMMARY();
    if(l.QUALIFIED()||c.passed!=81||c.failed!=1||c.pending)return false;
    LEDGER clean{};
    for(unsigned i=0;i<G::COUNT;++i)if(!clean.RECORD(i,OUTCOME::PASS))return false;
    return clean.QUALIFIED();
}
static_assert(FIXTURE());
}
