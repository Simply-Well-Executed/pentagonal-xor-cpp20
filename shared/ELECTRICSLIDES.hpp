// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::PHYSICS_LAB::ELECTRICSLIDES {
inline constexpr unsigned LABORATORY = 4;
struct COUNT { unsigned long long value; bool valid; };
constexpr COUNT FASTBOOLEAN(unsigned n) noexcept {
    return n < 64 ? COUNT{1ULL << n,true} : COUNT{0,false};
}
constexpr unsigned long long ALTERNATOR(unsigned long long a,
                                        unsigned long long mask) noexcept {
    return a ^ mask;
}
struct SigmaSigmaPiDelta {
    unsigned left, right, product;
    int residual;
};
constexpr SigmaSigmaPiDelta WITNESS(bool a,bool b) noexcept {
    return {unsigned(a),unsigned(b),unsigned(a)*unsigned(b),int(a)-int(b)};
}
inline constexpr char32_t SIGMA=U'\u03A3', SUM=U'\u2211';
inline constexpr char32_t PI=U'\u03A0', PRODUCT=U'\u220F';
inline constexpr char32_t DELTA=U'\u0394', INCREMENT=U'\u2206';
inline constexpr char32_t MIDDLE_DOT=U'\u00B7', DOT=U'\u22C5';
static_assert(FASTBOOLEAN(9).value==512);
static_assert(FASTBOOLEAN(0).value==1);
static_assert(!FASTBOOLEAN(64).valid);
static_assert(ALTERNATOR(ALTERNATOR(5,7),7)==5);
static_assert(WITNESS(true,false).residual==1);
static_assert(WITNESS(false,true).residual==-1);
static_assert(WITNESS(true,true).product==1);
static_assert(SIGMA!=SUM && PI!=PRODUCT && DELTA!=INCREMENT && MIDDLE_DOT!=DOT);
}
