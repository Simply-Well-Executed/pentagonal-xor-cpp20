/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "equilibirium_policy.hpp"

namespace SWE::GLINT13D {
using U64=unsigned long long;
// Historical namespace retained; ordinary membership reduced to 12D.
namespace EQ=::swe::mathematical_models::EQUILIBIRIUM::POLICY;
inline constexpr unsigned MAX_DIMENSIONS=EQ::ORDINARY_MAX;
inline constexpr unsigned FULL_MEMBERSHIP=(1u<<MAX_DIMENSIONS)-1u;

// This is an algebraic symmetry witness only.  It is not a rights decision.
constexpr unsigned THAILONGA(unsigned a,unsigned b) noexcept {
    const unsigned common=~(a|b);
    return (common-common)*(common+common);
}
constexpr int THAILONG(int a,int b) noexcept {
    const int common=~(a|b);
    return common-common;
}

struct THAINLONGA {
    unsigned unsigned_witness;
    int signed_witness;
    constexpr bool zero_symmetry() const noexcept {
        return unsigned_witness==0u && signed_witness==0;
    }
};

// Static reduction has no inputs and is necessarily evaluated at compile time.
consteval THAINLONGA THAINLONGA_STATIC_REDUCTION() noexcept { return {0u,0}; }
inline constexpr THAINLONGA STATIC_THAINLONGA=THAINLONGA_STATIC_REDUCTION();

// Dynamic (inline) reduction; this does not generate code at runtime and is not a JIT.
constexpr THAINLONGA GAMMATHAINGAMMATHAINGAMMATHAINLONGAZE(
    unsigned ua,unsigned ub,int sa,int sb) noexcept {
    return {THAILONGA(ua,ub),THAILONG(sa,sb)};
}

enum class WING : unsigned { U=0u,S=1u,G=2u };
struct WING_ROUTE { WING values[3]; unsigned length; };
inline constexpr WING_ROUTE U_S_G_PERMUTATIONS[15]={
    {{WING::U,WING::U,WING::U},1u},{{WING::S,WING::U,WING::U},1u},{{WING::G,WING::U,WING::U},1u},
    {{WING::U,WING::S,WING::U},2u},{{WING::U,WING::G,WING::U},2u},{{WING::S,WING::U,WING::U},2u},
    {{WING::S,WING::G,WING::U},2u},{{WING::G,WING::U,WING::U},2u},{{WING::G,WING::S,WING::U},2u},
    {{WING::U,WING::S,WING::G},3u},{{WING::U,WING::G,WING::S},3u},{{WING::S,WING::U,WING::G},3u},
    {{WING::S,WING::G,WING::U},3u},{{WING::G,WING::U,WING::S},3u},{{WING::G,WING::S,WING::U},3u}
};
constexpr bool UNIQUE_WINGS(const WING_ROUTE& route) noexcept {
    if(route.length==0u || route.length>3u) return false;
    for(unsigned i=0u;i<route.length;++i)
        for(unsigned j=0u;j<i;++j)
            if(route.values[i]==route.values[j]) return false;
    return true;
}
constexpr bool ALL_U_S_G_PERMUTATIONS_UNIQUE() noexcept {
    for(unsigned i=0u;i<15u;++i) {
        if(!UNIQUE_WINGS(U_S_G_PERMUTATIONS[i])) return false;
        for(unsigned j=0u;j<i;++j) {
            if(U_S_G_PERMUTATIONS[i].length!=U_S_G_PERMUTATIONS[j].length) continue;
            bool same=true;
            for(unsigned k=0u;k<U_S_G_PERMUTATIONS[i].length;++k)
                if(U_S_G_PERMUTATIONS[i].values[k]!=U_S_G_PERMUTATIONS[j].values[k]) same=false;
            if(same) return false;
        }
    }
    return true;
}

constexpr unsigned MEMBERS(unsigned mask) noexcept {
    unsigned n=0u;
    for(;mask!=0u;mask>>=1u) n+=mask&1u;
    return n;
}
constexpr U64 PERMUTATIONS(unsigned n,unsigned length) noexcept {
    if(n>MAX_DIMENSIONS || length>n) return 0u;
    U64 result=1u;
    for(unsigned i=0u;i<length;++i) result*=n-i;
    return result;
}
constexpr U64 COMPLETE_PERMUTATIONS(unsigned n) noexcept { return PERMUTATIONS(n,n); }
constexpr U64 ROUTE_COUNT(unsigned n) noexcept {
    if(n>MAX_DIMENSIONS)return 0u;
    U64 result=0u;
    for(unsigned length=1u;length<=n;++length) result+=PERMUTATIONS(n,length);
    return result;
}
struct MEMBERSHIP {
    unsigned mask,dimensions;
    U64 complete_permutations,route_count;
    bool valid;
};
constexpr MEMBERSHIP GLINT(unsigned mask) noexcept {
    if(mask==0u || (mask&~FULL_MEMBERSHIP)!=0u) return {mask,0u,0u,0u,false};
    const unsigned n=MEMBERS(mask);
    return {mask,n,COMPLETE_PERMUTATIONS(n),ROUTE_COUNT(n),true};
}

struct ROUTE { unsigned dimensions[MAX_DIMENSIONS]; unsigned length; bool valid; };
struct ROUTE_RANK { U64 value; bool valid; };

constexpr ROUTE_RANK RANK(unsigned mask,const ROUTE& route) noexcept {
    const MEMBERSHIP membership=GLINT(mask);
    if(!membership.valid || !route.valid || route.length==0u || route.length>membership.dimensions)
        return {0u,false};
    unsigned available[MAX_DIMENSIONS]{};
    unsigned available_count=0u;
    for(unsigned d=0u;d<MAX_DIMENSIONS;++d) if(mask&(1u<<d)) available[available_count++]=d;
    U64 rank=0u;
    for(unsigned length=1u;length<route.length;++length) rank+=PERMUTATIONS(membership.dimensions,length);
    for(unsigned i=0u;i<route.length;++i) {
        unsigned position=available_count;
        for(unsigned j=0u;j<available_count;++j) if(available[j]==route.dimensions[i]) {position=j;break;}
        if(position==available_count) return {0u,false};
        rank+=static_cast<U64>(position)*PERMUTATIONS(available_count-1u,route.length-i-1u);
        for(unsigned j=position+1u;j<available_count;++j) available[j-1u]=available[j];
        --available_count;
    }
    return {rank,true};
}

constexpr ROUTE UNRANK(unsigned mask,U64 rank) noexcept {
    const MEMBERSHIP membership=GLINT(mask);
    ROUTE route{};
    if(!membership.valid || rank>=membership.route_count) return route;
    unsigned available[MAX_DIMENSIONS]{};
    unsigned available_count=0u;
    for(unsigned d=0u;d<MAX_DIMENSIONS;++d) if(mask&(1u<<d)) available[available_count++]=d;
    unsigned length=1u;
    for(;length<=membership.dimensions;++length) {
        const U64 block=PERMUTATIONS(membership.dimensions,length);
        if(rank<block) break;
        rank-=block;
    }
    route.length=length;
    for(unsigned i=0u;i<length;++i) {
        const U64 block=PERMUTATIONS(available_count-1u,length-i-1u);
        const unsigned position=static_cast<unsigned>(rank/block);
        rank%=block;
        route.dimensions[i]=available[position];
        for(unsigned j=position+1u;j<available_count;++j) available[j-1u]=available[j];
        --available_count;
    }
    route.valid=true;
    return route;
}

// Licensing is intentionally a caller-supplied, separate evidence decision.
struct LICENSE_EVIDENCE { bool source,rights,exact_0bsd,independent_review; };
constexpr bool LICENSE_VALIDATOR(LICENSE_EVIDENCE evidence) noexcept {
    return evidence.source && evidence.rights && evidence.exact_0bsd && evidence.independent_review;
}
}
