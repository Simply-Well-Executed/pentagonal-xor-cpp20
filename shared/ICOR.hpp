// SPDX-License-Identifier: 0BSD
#pragma once
#include "ROUTE.hpp"
namespace SWE::icor {
namespace R=swe::routing;
using NODE=R::ROUTE_NODE;
enum class ORIGIN : unsigned char { INITIAL, REORIGIN, CONTINUATION };
enum class PASS : unsigned char { CIA, C_TO_A, A_TO_C_FIRST, A_TO_C_SECOND, I_UTURN_A };
struct LEG {
    PASS pass;
    ORIGIN origin;
    unsigned count;
    NODE node[4];
};
inline constexpr unsigned PASSES=5;
struct TRACE { LEG leg[PASSES]; };
constexpr TRACE BUILD() noexcept {
    using N=NODE;
    const auto turn=R::REVERSE_I_UTURN_A();
    return {{
        {PASS::CIA,ORIGIN::INITIAL,3,{N::C,R::FORWARD(N::C),R::FORWARD(N::I),N::C}},
        {PASS::C_TO_A,ORIGIN::REORIGIN,2,{N::C,R::REVERSE(N::C),N::C,N::C}},
        {PASS::A_TO_C_FIRST,ORIGIN::CONTINUATION,2,{N::A,R::FORWARD(N::A),N::C,N::C}},
        {PASS::A_TO_C_SECOND,ORIGIN::REORIGIN,2,{N::A,R::FORWARD(N::A),N::C,N::C}},
        {PASS::I_UTURN_A,ORIGIN::REORIGIN,4,{turn.start,turn.uturn,R::FORWARD(turn.uturn),turn.hit}}
    }};
}
constexpr bool VERIFY(const TRACE& t) noexcept {
    const auto expected=BUILD();
    for(unsigned i=0;i<PASSES;++i) {
        const auto& a=t.leg[i];const auto& b=expected.leg[i];
        if(a.pass!=b.pass||a.origin!=b.origin||a.count!=b.count)return false;
        for(unsigned n=0;n<4;++n)if(a.node[n]!=b.node[n])return false;
    }
    return true;
}
constexpr unsigned EDGES(const TRACE& t) noexcept {
    if(!VERIFY(t))return 0;
    unsigned result=0;
    for(const auto& l:t.leg)result+=l.count-1;
    return result;
}
static_assert(VERIFY(BUILD())&&EDGES(BUILD())==8);
inline constexpr bool REORIGIN_IS_EDGE=false;
inline constexpr bool REPEATED_PASS_MAY_BE_DEDUPLICATED=false;
inline constexpr bool TERMINAL_A_IS_VERDICT=false;
}
