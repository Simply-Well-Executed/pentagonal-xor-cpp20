// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMMON_LAW.hpp"
namespace swe::starya {
enum class LANE : unsigned char { left, centrix, right };
enum class OUTCOME : unsigned char { success, hold, cancel };
using WORD = unsigned long long;
struct PENTAGON final { bool bit[5]; };
constexpr bool PENTAGONAL_XOR(PENTAGON p) noexcept {
    return p.bit[0]^p.bit[1]^p.bit[2]^p.bit[3]^p.bit[4];
}
struct TRIDENT final { PENTAGON left, centrix, right; };
struct WITNESS final {
    TRIDENT source;
    bool left_xor, centrix_xor, right_xor;
    WORD xor_stage, or_stage, xand_stage, norp_stage, ping_stage;
    bool qualified;
};
struct OPERATORS final {
    WORD (*XAND)(WORD,WORD) noexcept;
    WORD (*NORP)(WORD,WORD) noexcept;
    bool (*PING)(WORD, const TRIDENT&) noexcept;
};
constexpr WITNESS STARYA(TRIDENT t, OPERATORS o) noexcept {
    const bool l=PENTAGONAL_XOR(t.left);
    const bool c=PENTAGONAL_XOR(t.centrix);
    const bool r=PENTAGONAL_XOR(t.right);
    const WORD x=WORD(l)^WORD(c)^WORD(r);
    const WORD y=x|WORD(c);
    WITNESS w{t,l,c,r,x,y,0,0,0,false};
    if (!o.XAND || !o.NORP || !o.PING) return w;
    w.xand_stage=o.XAND(y,WORD(l));
    w.norp_stage=o.NORP(w.xand_stage,WORD(r));
    w.qualified=o.PING(w.norp_stage,t);
    w.ping_stage=WORD(w.qualified);
    return w;
}
// Explicit selection: HOLD and CANCEL cannot become SUCCESS by parity.
constexpr OUTCOME ROUTER(OUTCOME original, bool qualified) noexcept {
    if (original==OUTCOME::cancel) return OUTCOME::cancel;
    return COMMON_LAW::ALL([&]() noexcept {return original==OUTCOME::success;},[&]() noexcept {return qualified;}) ? OUTCOME::success : OUTCOME::hold;
}
// Geometry standard form: a right regular pentagonal pyramid per lane.
// Exact symbolic coefficients; lengths in one consistent unit.
// a^2 = side_squared*(5+2*sqrt(5))/20
// R^2 = side_squared*(5+sqrt(5))/10
// l^2 = height_squared + a^2
// A_base = 5*s*a/2; A_total = 5*s*(a+l)/2; V=5*s*a*h/6.
struct GEOMETRY final {
    WORD side, height, side_squared, height_squared;
    bool valid;
};
constexpr GEOMETRY STANDARD(WORD s, WORD h) noexcept {
    constexpr WORD limit=0xffffffffULL;
    if (!s || !h || s>limit || h>limit) return {};
    return {s,h,s*s,h*h,true};
}
static_assert(PENTAGONAL_XOR({{true,false,true,false,true}}));
static_assert(!PENTAGONAL_XOR({{true,false,true,false,false}}));
static_assert(ROUTER(OUTCOME::cancel,true)==OUTCOME::cancel);
static_assert(ROUTER(OUTCOME::hold,true)==OUTCOME::hold);
static_assert(ROUTER(OUTCOME::success,false)==OUTCOME::hold);
static_assert(STANDARD(3,4).side_squared==9);
static_assert(!STANDARD(0,4).valid);
}
