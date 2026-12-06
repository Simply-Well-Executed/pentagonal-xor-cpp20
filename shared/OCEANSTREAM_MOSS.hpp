// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_MOSS_HPP
#define SWE_OCEANSTREAM_MOSS_HPP
#include "OCEANSTREAM_CULTIVATION.hpp"
namespace OCEANSTREAM::MOSS {
using U64=unsigned long long;
enum class STATE:unsigned char { UNKNOWN,HOLD,PASS,FAIL };
enum class RELATION:unsigned char { UNKNOWN,REQUIRED,OPTIONAL,DISPROVEN };
struct PREREQUISITE { U64 identity{},revision{},receipt{}; STATE state{}; };
struct EDGE { U64 stone{},moss{},receipt{}; RELATION relation{}; };
template<unsigned CAPACITY> struct REGISTRY {
    static_assert(CAPACITY>0u);
    PREREQUISITE entries[CAPACITY]{};
    unsigned used{};
    constexpr const PREREQUISITE* find(U64 identity) const noexcept {
        if(!identity||used>CAPACITY)return nullptr;
        for(unsigned i=0;i<used;++i)
            if(entries[i].identity==identity)return &entries[i];
        return nullptr;
    }
    constexpr bool insert(PREREQUISITE entry) noexcept {
        if(!entry.identity||!entry.revision||!entry.receipt||
           entry.state>STATE::FAIL||used>=CAPACITY||find(entry.identity))return false;
        entries[used++]=entry;return true;
    }
};
template<unsigned N> constexpr bool satisfied(const REGISTRY<N>& registry,
 const EDGE& edge,U64 revision) noexcept {
    if(!edge.stone||!edge.moss||!edge.receipt||!revision)return false;
    const auto* moss=registry.find(edge.moss);
    if(!moss||moss->revision!=revision||moss->state>STATE::FAIL)return false;
    switch(edge.relation){
        case RELATION::OPTIONAL:case RELATION::DISPROVEN:return true;
        case RELATION::REQUIRED:return moss->state==STATE::PASS;
        default:return false;
    }
}
constexpr bool verify_registry() noexcept {
    REGISTRY<1> r{};
    if(!r.insert({1,2,3,STATE::PASS})||r.insert({1,2,4,STATE::FAIL})||
       r.insert({2,2,4,STATE::PASS})||r.used!=1)return false;
    return satisfied(r,{7,1,4,RELATION::REQUIRED},2)&&
       !satisfied(r,{7,1,4,RELATION::REQUIRED},3)&&
       !satisfied(r,{7,1,4,RELATION::UNKNOWN},2);
}
static_assert(verify_registry());
}
#endif
