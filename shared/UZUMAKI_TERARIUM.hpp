// SPDX-License-Identifier: 0BSD
#pragma once

// UZUMAKI / THREADED / GLINTING / TREELINE
// EXPLORATORY LAB model distilled from the 2026-12-04 geometry thread.
//
// Standard mathematics kept distinct from project-local vocabulary:
// * Archimedean spiral: r(theta)=a+b*theta.
// * A local tangent can be represented by direction (dx,dy); finite slope m=dy/dx
//   exists only when dx!=0.  y=m*x+b_line is then the tangent line.
// * exp(x) is natural-base exponential growth; ln(x) is its inverse.
// Project-local thetaTAN/thetan/thett/bobbafett are aliases for the angular
// parameter only. They do NOT redefine the standard tan() function.
// THREADED, GLINTING and TREELINE below are project-local model names.
// CROSS_THREAD remains deliberately undefined: THREADED != CROSS_THREAD.

namespace SWE::UZUMAKI_LAB {
using S64=long long;

struct Ratio {
    S64 n;
    S64 d;
    bool valid;
};

constexpr S64 ABS(S64 v) noexcept { return v<0?-v:v; }
constexpr S64 GCD(S64 a,S64 b) noexcept {
    a=ABS(a); b=ABS(b);
    while(b!=0){ const S64 r=a%b; a=b; b=r; }
    return a==0?1:a;
}
constexpr Ratio RATIO(S64 n,S64 d) noexcept {
    if(d==0) return {0,1,false};
    if(d<0){ n=-n; d=-d; }
    const S64 g=GCD(n,d);
    return {n/g,d/g,true};
}
constexpr Ratio ADD(Ratio a,Ratio b) noexcept {
    return (!a.valid||!b.valid)?Ratio{0,1,false}:RATIO(a.n*b.d+b.n*a.d,a.d*b.d);
}
constexpr Ratio MUL(Ratio a,Ratio b) noexcept {
    return (!a.valid||!b.valid)?Ratio{0,1,false}:RATIO(a.n*b.n,a.d*b.d);
}
constexpr Ratio NEG(Ratio a) noexcept { return a.valid?Ratio{-a.n,a.d,true}:a; }
constexpr bool EQ(Ratio a,Ratio b) noexcept {
    return a.valid&&b.valid&&a.n==b.n&&a.d==b.d;
}

// Canonical traversal supplied by the author.
// Display notation is:
// L0 — L1 — L3 — L4 — L5 — L6 — L8 — L2 — L9
inline constexpr unsigned FORWARD[9]={0u,1u,3u,4u,5u,6u,8u,2u,9u};
inline constexpr unsigned REVERSE[9]={9u,2u,8u,6u,5u,4u,3u,1u,0u};

constexpr bool BIDI_RESTORES() noexcept {
    for(unsigned i=0;i<9;++i)
        if(FORWARD[i]!=REVERSE[8u-i]) return false;
    return true;
}

// One EEM/equivalence invariant: all selected side lengths may share one L.
// Route identity remains separate from equality of length.
struct EqualLength {
    S64 L[4];
};
constexpr bool EEM(EqualLength q) noexcept {
    return q.L[0]==q.L[1]&&q.L[1]==q.L[2]&&q.L[2]==q.L[3];
}

// UZUMAKI tangent witness.
// Trigonometric evaluation is caller-supplied as exact/rational witnesses so
// this header does not pretend to provide exact transcendental sin/cos.
struct ThetaTAN {
    Ratio theta;
    Ratio sin_theta;
    Ratio cos_theta;
};
using thetan=ThetaTAN;
using thett=ThetaTAN;
using bobbafett=ThetaTAN;

struct Tangent {
    Ratio radius;
    Ratio x;
    Ratio y;
    Ratio dx;
    Ratio dy;
    Ratio m;
    Ratio b_line;
    bool finite_y_equals_mx_plus_b;
};

// r=a+b*theta
// x=r*cos(theta), y=r*sin(theta)
// dx=b*cos(theta)-r*sin(theta)
// dy=b*sin(theta)+r*cos(theta)
constexpr Tangent UZUMAKI(Ratio a,Ratio radial_b,ThetaTAN t) noexcept {
    const Ratio r=ADD(a,MUL(radial_b,t.theta));
    const Ratio x=MUL(r,t.cos_theta);
    const Ratio y=MUL(r,t.sin_theta);
    const Ratio dx=ADD(MUL(radial_b,t.cos_theta),NEG(MUL(r,t.sin_theta)));
    const Ratio dy=ADD(MUL(radial_b,t.sin_theta),MUL(r,t.cos_theta));
    if(!dx.valid||dx.n==0) return {r,x,y,dx,dy,{0,1,false},{0,1,false},false};
    const Ratio m=RATIO(dy.n*dx.d,dy.d*dx.n);
    const Ratio b_line=ADD(y,NEG(MUL(m,x)));
    return {r,x,y,dx,dy,m,b_line,true};
}

// VARIANT equation: sigma of caller-supplied local y=m*x+b_line witnesses
// after a signed sliding scalar. This is a finite algebraic aggregate, not
// statistical variance and not a claim that the spiral itself is one line.
template<unsigned N>
constexpr Ratio VARIANT_SIGMA(const Tangent (&t)[N],Ratio sliding_scalar,Ratio x) noexcept {
    Ratio sigma=RATIO(0,1);
    for(unsigned i=0;i<N;++i){
        if(!t[i].finite_y_equals_mx_plus_b) return {0,1,false};
        const Ratio local_y=ADD(MUL(t[i].m,x),t[i].b_line);
        sigma=ADD(sigma,MUL(sliding_scalar,local_y));
    }
    return sigma;
}

// THREADED: scalar orientation witness. In this project-local protocol one
// BiDi reversal is tagged -1. This is NOT a theorem that scalars are negative.
constexpr int THREADED() noexcept { return BIDI_RESTORES()?-1:0; }

// GLINTING: look-ahead/prediction only. It may predict +1 but cannot certify it.
constexpr int GLINTING() noexcept { return THREADED()==-1?+1:0; }

// Independent proof witness: reversing the reverse restores canonical order.
constexpr int BIDI_PROVEN() noexcept { return BIDI_RESTORES()?+1:0; }

template<class Thread>
struct THREADED_GLINTING_BIDI {
    Thread forward;
    Thread reverse;
    Thread restored;
    int threaded;
    int glinted;
    int proven;
    constexpr bool PING() const noexcept {
        return threaded==-1 && glinted==+1 && proven==+1 &&
               restored==forward;
    }
};

// TREELINE is the capability boundary for forward tree growth.
// Wikipedia's ecological concept is a boundary: inside it trees are capable
// of growing; beyond it environmental conditions prevent tree growth.
// Therefore TREELINE does not invent a universal exp(), log(), or Euler growth
// law. Growth amount belongs to a separately evidenced biological model.
enum class TreeLineState : unsigned { inside, boundary, beyond };

struct TREELINE {
    Ratio position;
    Ratio limit;
    TreeLineState state;
    bool growth_capable;
};

constexpr TREELINE LOCATE_TREELINE(Ratio position,Ratio limit) noexcept {
    if(!position.valid||!limit.valid) return {{0,1,false},{0,1,false},
                                              TreeLineState::beyond,false};
    const S64 left=position.n*limit.d;
    const S64 right=limit.n*position.d;
    if(left<right) return {position,limit,TreeLineState::inside,true};
    if(left==right) return {position,limit,TreeLineState::boundary,true};
    return {position,limit,TreeLineState::beyond,false};
}

// ACORN -> TREE remains ALONZ custody. TREELINE only answers whether a supplied
// position is still in the zone capable of supporting forward tree growth.
constexpr bool GROWS_FORWARDS(const TREELINE& line) noexcept {
    return line.growth_capable && line.state!=TreeLineState::beyond;
}

static_assert(BIDI_RESTORES());
static_assert(THREADED()==-1);
static_assert(GLINTING()==+1);
static_assert(BIDI_PROVEN()==+1);
static_assert(EEM({{7,7,7,7}}));
static_assert(!EEM({{7,7,8,7}}));

constexpr ThetaTAN ZERO_THETA{RATIO(0,1),RATIO(0,1),RATIO(1,1)};
constexpr Tangent ZERO_TANGENT=UZUMAKI(RATIO(2,1),RATIO(1,1),ZERO_THETA);
static_assert(ZERO_TANGENT.finite_y_equals_mx_plus_b);
static_assert(EQ(ZERO_TANGENT.radius,RATIO(2,1)));
static_assert(EQ(ZERO_TANGENT.m,RATIO(2,1)));
static_assert(EQ(ZERO_TANGENT.b_line,RATIO(-4,1)));

constexpr TREELINE WITHIN_LINE=LOCATE_TREELINE(RATIO(9,1),RATIO(10,1));
constexpr TREELINE AT_LINE=LOCATE_TREELINE(RATIO(10,1),RATIO(10,1));
constexpr TREELINE BEYOND_LINE=LOCATE_TREELINE(RATIO(11,1),RATIO(10,1));
static_assert(GROWS_FORWARDS(WITHIN_LINE));
static_assert(GROWS_FORWARDS(AT_LINE));
static_assert(!GROWS_FORWARDS(BEYOND_LINE));

inline constexpr bool CROSS_THREAD_IMPLEMENTED=false;
inline constexpr bool UNIVERSAL_TREE_GROWTH_LAW_INFERRED=false;
static_assert(!CROSS_THREAD_IMPLEMENTED && !UNIVERSAL_TREE_GROWTH_LAW_INFERRED);
} // namespace SWE::UZUMAKI_LAB
