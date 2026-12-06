// SPDX-License-Identifier: 0BSD
#pragma once
#include "nullrpc.hpp"
namespace PRISMSCRIBING::TOOLONG::PRODUCTS::REFORGING {
using U64 = unsigned long long;
static_assert(sizeof(U64) == 8);
constexpr U64 LIMIT = ~U64{0};
enum class STATUS : unsigned char { verified, range_hold, mismatch };
struct WITNESS {
    U64 x, y, original, reforged, triangular;
    bool negative;
    STATUS status;
};
struct CHECKED { U64 value; bool valid; };
constexpr CHECKED multiply(U64 a, U64 b) {
    if (b && a > LIMIT / b) return {0, false};
    return {a*b, true};
}
constexpr CHECKED original(U64 n) {
    return n == 0 ? CHECKED{0,true} : multiply(n,n-1);
}
constexpr CHECKED triangle(U64 n) {
    if (!n) return {0,true};
    return (n & 1) ? multiply(n,(n-1)/2) : multiply(n/2,n-1);
}
constexpr WITNESS KITE(U64 x, U64 y) {
    WITNESS w{x,y,0,0,0,false,STATUS::range_hold};
    const U64 hi=x>y?x:y, lo=x>y?y:x;
    if (hi==lo || hi==1) { w.status=STATUS::verified; return w; }
    w.negative=x<y;
    const auto a=original(hi), b=original(lo);
    const auto t=triangle(hi), u=triangle(lo);
    if (!a.valid || !b.valid || !t.valid || !u.valid) return w;
    if (lo > LIMIT-(hi-1)) return w;
    const auto f=multiply(hi-lo,(hi-1)+lo);
    const auto g=multiply(2,t.value-u.value);
    if (!f.valid || !g.valid) return w;
    w.original=a.value-b.value;
    w.reforged=f.value;
    w.triangular=g.value;
    w.status=(w.original==w.reforged && w.reforged==w.triangular)
        ? STATUS::verified : STATUS::mismatch;
    return w;
}
// DEKETANA: break, reforge, verify, preserve.
// Historical spelling: DEKATANA. Symbolic seal: PENCE / PENNY / SHECKLE.
constexpr char SEAL[] = "PENCE / PENNY / SHECKLE";
constexpr char MNEMONIC[] = "K P M G K P M G K P M KP M KP KP KP KMPGR";
constexpr char PUMP_HINT[] = "-50txG";
// Mnemonic and CROSS NORT are not executable until defined.
static_assert(KITE(10,8).reforged==34 && KITE(10,8).status==STATUS::verified);
static_assert(KITE(8,10).negative && KITE(8,10).reforged==34);
static_assert(KITE(0,1).status==STATUS::verified && !KITE(0,1).negative);
static_assert(KITE(LIMIT,LIMIT).status==STATUS::verified);
static_assert(KITE(LIMIT,0).status==STATUS::range_hold);
}

namespace PRISMSCRIBING::TOOLONG::PRODUCTS::REFORGING {
struct ORG final { using INPUT = U64; };
struct IMP final {
    static constexpr WITNESS RUN(U64 x, U64 y) noexcept { return KITE(x,y); }
};
struct INT final {
    static constexpr bool VERIFY() noexcept {
        const auto a=IMP::RUN(10,8), b=IMP::RUN(8,10);
        return a.status==STATUS::verified && b.status==STATUS::verified &&
            a.original==34 && a.reforged==34 && a.triangular==34 &&
            b.original==34 && b.reforged==34 && b.triangular==34 &&
            !a.negative && b.negative &&
            IMP::RUN(LIMIT,0).status==STATUS::range_hold;
    }
};
using CONTRACT = SWE::nullRPC<ORG,IMP,INT>;
static_assert(CONTRACT::VERIFY());
static_assert(!CONTRACT::REMOTE_CALLS && !CONTRACT::NETWORK);
}

// FOLD consumes the existing REFORGING witness, retaining all three routes.
// TRALITAI and EQUALATERALTRI name the same invariant, not separate algorithms.
namespace PRISMSCRIBING::TOOLONG::PRODUCTS::FOLD {
using REFORGING::WITNESS;
using REFORGING::STATUS;
constexpr bool TRALITAI(const WITNESS& w) {
    const auto expected = REFORGING::KITE(w.x, w.y);
    return w.status == STATUS::verified && expected.status == STATUS::verified &&
        w.original == w.reforged && w.reforged == w.triangular &&
        w.original == expected.original && w.reforged == expected.reforged &&
        w.triangular == expected.triangular && w.negative == expected.negative;
}
constexpr bool EQUALATERALTRI(const WITNESS& w) {
    return TRALITAI(w);
}
static_assert(TRALITAI(REFORGING::KITE(10,8)));
static_assert(EQUALATERALTRI(REFORGING::KITE(8,10)));
static_assert(!TRALITAI(REFORGING::KITE(REFORGING::LIMIT,0)));
}

namespace PRISMSCRIBING::TOOLONG::PRODUCTS::FOLD {
struct ORG final { using INPUT = WITNESS; };
struct IMP final {
    static constexpr bool RUN(const WITNESS& w) noexcept { return TRALITAI(w); }
};
struct INT final {
    static constexpr bool VERIFY() noexcept {
        auto w=REFORGING::KITE(10,8);
        if (!IMP::RUN(w)) return false;
        w.original=w.reforged=w.triangular=36;
        return !IMP::RUN(w) && IMP::RUN(REFORGING::KITE(8,10)) &&
            !IMP::RUN(REFORGING::KITE(REFORGING::LIMIT,0));
    }
};
using CONTRACT = SWE::nullRPC<ORG,IMP,INT>;
static_assert(CONTRACT::VERIFY());
static_assert(!CONTRACT::REMOTE_CALLS && !CONTRACT::NETWORK);
}
