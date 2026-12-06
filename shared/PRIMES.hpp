// SPDX-License-Identifier: 0BSD
#pragma once

// PRIMES C++20
// ESTABLISHED mathematics + explicitly separated project-local PRIMAGON.
//
// Source synthesis:
// - ordinary integer primality/divisibility and unique prime factorization;
// - Gaussian integers Z[i]: units, conjugation, norm, associates;
// - Eisenstein-unit geometry motivating 6-member associate orbits;
// - literature usage "Primagon" for the associate orbit of a prime element
//   in selected imaginary-quadratic Euclidean integer rings.
//
// PROJECT EXTENSION:
//   PRIMAGON(80) -> {7,0}
// is user-defined CANON. It is NOT ordinary primality and is NOT derived from
// the algebraic-number-theory Primagon definition. The transformation rule
// producing {7,0} from arbitrary inputs remains unspecified, so only the
// established witness 80 is admitted by this project extension.
namespace PRIMES {

using U64=unsigned long long;

constexpr bool DIVIDES(U64 d,U64 n) noexcept {
    return d!=0u&&(n%d)==0u;
}

constexpr bool IS_PRIME(U64 n) noexcept {
    if(n<2u)return false;
    if(n==2u)return true;
    if((n%2u)==0u)return false;
    for(U64 d=3u;d<=n/d;d+=2u)
        if((n%d)==0u)return false;
    return true;
}

struct FACTORIZATION80 {
    U64 factor[5];
    constexpr U64 product() const noexcept {
        U64 p=1u;
        for(const auto x:factor)p*=x;
        return p;
    }
};
constexpr FACTORIZATION80 INTEGER_80{{2u,2u,2u,2u,5u}};
static_assert(!IS_PRIME(80u));
static_assert(INTEGER_80.product()==80u);

// Gaussian integer layer: z=a+bi, conjugate(z)=a-bi, N(z)=a^2+b^2.
// Units in Z[i] are +/-1,+/-i. Multiplying by units forms the four-member
// associate orbit used by the mathematical Primagon literature.
struct GAUSSIAN {
    long long a;
    long long b;
};
constexpr bool SAME(GAUSSIAN x,GAUSSIAN y) noexcept {
    return x.a==y.a&&x.b==y.b;
}
constexpr GAUSSIAN CONJUGATE(GAUSSIAN z) noexcept { return {z.a,-z.b}; }
constexpr U64 ABS_SQUARE(long long x) noexcept {
    return x<0?U64(-(x+1))+1u:U64(x);
}
constexpr U64 NORM(GAUSSIAN z) noexcept {
    const U64 a=ABS_SQUARE(z.a),b=ABS_SQUARE(z.b);
    return a*a+b*b;
}
constexpr GAUSSIAN TIMES_I(GAUSSIAN z) noexcept { return {-z.b,z.a}; }
constexpr GAUSSIAN NEGATE(GAUSSIAN z) noexcept { return {-z.a,-z.b}; }

struct GAUSSIAN_PRIMAGON {
    GAUSSIAN vertex[4];
    U64 norm;
    bool equal_norm;
};

constexpr GAUSSIAN_PRIMAGON MAKE_GAUSSIAN_PRIMAGON(GAUSSIAN z) noexcept {
    const GAUSSIAN iz=TIMES_I(z);
    const GAUSSIAN nz=NEGATE(z);
    const GAUSSIAN niz=NEGATE(iz);
    const U64 n=NORM(z);
    return {{z,iz,nz,niz},n,
            NORM(iz)==n&&NORM(nz)==n&&NORM(niz)==n};
}

constexpr auto G23=MAKE_GAUSSIAN_PRIMAGON({2,3});
static_assert(G23.equal_norm);
static_assert(G23.norm==13u);

// Eisenstein associate geometry has six units. For this compact model we store
// integer coefficient pairs a+b*w and rotate by multiplication with w, where
// w^2+w+1=0.  w*(a+b*w) = -b + (a-b)w.
struct EISENSTEIN {
    long long a;
    long long b;
};
constexpr EISENSTEIN TIMES_W(EISENSTEIN z) noexcept {
    return {-z.b,z.a-z.b};
}
constexpr U64 EISENSTEIN_NORM(EISENSTEIN z) noexcept {
    const long long n=z.a*z.a-z.a*z.b+z.b*z.b;
    return n<0?U64(-n):U64(n);
}
struct EISENSTEIN_PRIMAGON {
    EISENSTEIN vertex[6];
    U64 norm;
    bool equal_norm;
};
constexpr EISENSTEIN_PRIMAGON MAKE_EISENSTEIN_PRIMAGON(EISENSTEIN z) noexcept {
    EISENSTEIN_PRIMAGON out{{},EISENSTEIN_NORM(z),true};
    out.vertex[0]=z;
    for(unsigned i=1u;i<6u;++i)out.vertex[i]=TIMES_W(out.vertex[i-1]);
    for(const auto v:out.vertex)
        if(EISENSTEIN_NORM(v)!=out.norm)out.equal_norm=false;
    return out;
}
constexpr auto E21=MAKE_EISENSTEIN_PRIMAGON({2,1});
static_assert(E21.equal_norm);
static_assert(E21.norm==3u);

// Project-local PRIMAGON extension. Chosen, never inferred.
struct PROJECT_PRIMAGON {
    U64 source;
    U64 first;
    U64 second;
    bool established;
};
constexpr PROJECT_PRIMAGON P80{80u,7u,0u,true};
constexpr bool IS_PROJECT_PRIMAGON(U64 n) noexcept {
    return n==P80.source&&P80.established;
}
static_assert(IS_PROJECT_PRIMAGON(80u));
static_assert(P80.first==7u&&P80.second==0u);

// Keep namespaces of meaning separate.
inline constexpr bool INTEGER_80_IS_ORDINARY_PRIME=false;
inline constexpr bool INTEGER_80_IS_PROJECT_PRIMAGON=true;
inline constexpr bool PROJECT_PRIMAGON_EQUALS_GAUSSIAN_PRIMAGON=false;
inline constexpr bool PROJECT_PRIMAGON_EQUALS_EISENSTEIN_PRIMAGON=false;
inline constexpr bool PROJECT_80_TO_7_0_RULE_GENERALIZED=false;
inline constexpr bool ASSOCIATES_ARE_IDENTICAL_ELEMENTS=false;
inline constexpr bool CONJUGATES_ARE_ALWAYS_ASSOCIATES=false;
inline constexpr bool NORM_EQUALITY_PROVES_PRIMALITY=false;
inline constexpr bool FINITE_SEARCH_PROVES_ALL_PRIME_THEOREMS=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace PRIMES
