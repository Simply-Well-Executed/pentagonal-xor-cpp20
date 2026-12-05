// SPDX-License-Identifier: 0BSD
#pragma once

// GENETICS C++20
// EXPLORATORY / LAB
//
// Project-local combinatorial topology inspired by genetics vocabulary.
// IMPORTANT: 2 x 3D -> 9 is a BUTTERFLY invariant of this model, not a
// biological law and not a replacement for Mendelian genetics.
//
// Two 3-component inputs cross into the complete 3 x 3 output field.
// TriPiTri and PiTriPi are complementary traversals of the SAME nine
// canonical cells. Traversal never changes cell identity.

namespace SWE::GENETICS {

template<class T>
struct TRI {
    T v0;
    T v1;
    T v2;
};

template<class T>
struct CELL {
    T left;
    T right;
};

template<class T>
struct NINE {
    CELL<T> v[9];
};

constexpr unsigned INPUTS = 2u;
constexpr unsigned DIMENSIONS_PER_INPUT = 3u;
constexpr unsigned OUTPUTS = 9u;

template<class T>
constexpr NINE<T> PUNNET_SQUARE(TRI<T> x, TRI<T> y) noexcept {
    return {{
        {x.v0,y.v0}, {x.v0,y.v1}, {x.v0,y.v2},
        {x.v1,y.v0}, {x.v1,y.v1}, {x.v1,y.v2},
        {x.v2,y.v0}, {x.v2,y.v1}, {x.v2,y.v2}
    }};
}

// Canonical row-major wing.
inline constexpr unsigned TriPiTri[9] = {0,1,2,3,4,5,6,7,8};

// Complementary column-major wing over the same canonical cells.
inline constexpr unsigned PiTriPi[9] = {0,3,6,1,4,7,2,5,8};

// Project-local orientation vocabulary.
// NORTH_PAUL is the previously established orientation.
// SOUTH_PAW is NORTH_PAUL inclined 180 degrees in the 3 x 3 plane.
// A 180-degree turn maps canonical cell i to 8-i; it changes orientation,
// never canonical cell identity.
inline constexpr unsigned NORTH_PAUL[9] = {0,1,2,3,4,5,6,7,8};
inline constexpr unsigned SOUTH_PAW[9]  = {8,7,6,5,4,3,2,1,0};

constexpr unsigned TURN_180(unsigned canonical_cell) noexcept {
    return canonical_cell < 9u ? 8u-canonical_cell : canonical_cell;
}

template<class T>
constexpr NINE<T> SOUTH_PAW_FIELD(const NINE<T>& north) noexcept {
    return {{
        north.v[8], north.v[7], north.v[6],
        north.v[5], north.v[4], north.v[3],
        north.v[2], north.v[1], north.v[0]
    }};
}

constexpr bool PERMUTATION_0_TO_8(const unsigned (&p)[9]) noexcept {
    bool seen[9] = {};
    for(unsigned i=0;i<9;++i) {
        if(p[i]>=9u || seen[p[i]]) return false;
        seen[p[i]]=true;
    }
    return true;
}

constexpr bool SAME_CANONICAL_FIELD(
    const unsigned (&a)[9],
    const unsigned (&b)[9]) noexcept {
    if(!PERMUTATION_0_TO_8(a) || !PERMUTATION_0_TO_8(b)) return false;
    for(unsigned cell=0;cell<9;++cell) {
        bool in_a=false, in_b=false;
        for(unsigned i=0;i<9;++i) {
            in_a = in_a || a[i]==cell;
            in_b = in_b || b[i]==cell;
        }
        if(in_a!=in_b) return false;
    }
    return true;
}

template<class T>
struct BUTTERFLY {
    TRI<T> left_input;
    TRI<T> right_input;
    NINE<T> field;

    constexpr BUTTERFLY(TRI<T> a, TRI<T> b) noexcept
        : left_input(a), right_input(b), field(PUNNET_SQUARE(a,b)) {}
};

// Academic vocabulary boundary.
// Homozygous/heterozygous are established zygosity concepts. They are not
// inferred merely from BUTTERFLY position; an equality relation is required.
enum class Zygosity : unsigned char {
    homozygous,
    heterozygous,
    undetermined
};

template<class T>
constexpr Zygosity ZYGOSITY(CELL<T> c) noexcept {
    return c.left==c.right ? Zygosity::homozygous : Zygosity::heterozygous;
}

// The dance names are mnemonic-only. Actual mitosis/meiosis mechanisms are
// chromosome replication/segregation processes and are not implemented here.
enum class DivisionMnemonic : unsigned char {
    electric_slide_mitosis,
    square_dance_meiosis
};

static_assert(INPUTS==2u);
static_assert(DIMENSIONS_PER_INPUT==3u);
static_assert(OUTPUTS==9u);
static_assert(PERMUTATION_0_TO_8(TriPiTri));
static_assert(PERMUTATION_0_TO_8(PiTriPi));
static_assert(SAME_CANONICAL_FIELD(TriPiTri,PiTriPi));
static_assert(PERMUTATION_0_TO_8(NORTH_PAUL));
static_assert(PERMUTATION_0_TO_8(SOUTH_PAW));
static_assert(SAME_CANONICAL_FIELD(NORTH_PAUL,SOUTH_PAW));
static_assert(TURN_180(TURN_180(0u))==0u);
static_assert(TURN_180(TURN_180(4u))==4u);
static_assert(TURN_180(TURN_180(8u))==8u);

constexpr TRI<unsigned> A{1u,2u,3u};
constexpr TRI<unsigned> B{1u,4u,5u};
constexpr auto W=BUTTERFLY<unsigned>{A,B};
constexpr auto SOUTH_W=SOUTH_PAW_FIELD(W.field);
constexpr auto NORTH_AGAIN=SOUTH_PAW_FIELD(SOUTH_W);
static_assert(SOUTH_W.v[0].left==W.field.v[8].left);
static_assert(SOUTH_W.v[0].right==W.field.v[8].right);
static_assert(NORTH_AGAIN.v[0].left==W.field.v[0].left);
static_assert(NORTH_AGAIN.v[0].right==W.field.v[0].right);
static_assert(ZYGOSITY(W.field.v[0])==Zygosity::homozygous);
static_assert(ZYGOSITY(W.field.v[1])==Zygosity::heterozygous);

inline constexpr bool TWO_BY_THREED_TO_NINE_IS_BIOLOGICAL_LAW=false;
inline constexpr bool BUTTERFLY_CHANGES_CANONICAL_CELL_IDENTITY=false;

// The accessible Mendelian 2 x 2 teaching surface is intentionally separate
// from this project-local 3 x 3 BUTTERFLY topology. Do not silently reinterpret
// 2 x 3D -> 9 as Mendel's biological Punnett square.
inline constexpr bool BUTTERFLY_IS_MENDELIAN_TWO_BY_TWO=false;
inline constexpr bool PUNNETT_SQUARE_IDENTIFIES_PARENTAGE=false;

} // namespace SWE::GENETICS
