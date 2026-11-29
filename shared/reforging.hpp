// SPDX-License-Identifier: 0BSD
#pragma once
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
