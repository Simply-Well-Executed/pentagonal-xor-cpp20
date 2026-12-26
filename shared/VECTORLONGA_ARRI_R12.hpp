/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "VECTORLONGA_R11.hpp"
namespace SWE::VECTORLONGA_ARRI_R12 {
namespace M=VECTORLONGA_R11;
using U=M::U;using I=M::I;using Status=M::Status;
// New vocabulary only. No implicit migration from historical lanes.
enum class Lane:unsigned {A,B,C,D,E,Q};
inline constexpr Lane X=Lane::B,Y=Lane::C,Z=Lane::D;
inline constexpr unsigned lane_count=6;
struct Shape {unsigned rank{};U x{},y{},z{};};
inline constexpr U capacity_limit=4096;
constexpr bool size(Shape s,U& out) noexcept {
 if(!s.x||s.x>capacity_limit)return false;
 if(s.rank==1){if(s.y!=1||s.z!=1)return false;out=s.x;return true;}
 if(s.rank!=3||!s.y||!s.z||s.y>capacity_limit/s.x||
 s.z>capacity_limit/(s.x*s.y))return false;
 out=s.x*s.y*s.z;return true;
}
struct Coordinate {U x{},y{},z{};};
constexpr bool index(Shape s,Coordinate c,U& out) noexcept {
 U n{};if(!size(s,n)||c.x>=s.x||c.y>=s.y||c.z>=s.z)return false;
 const U i=(c.x*s.y+c.y)*s.z+c.z;
 if(i>=n)return false;
 out=i;return true;
}
constexpr bool coordinate(Shape s,U i,Coordinate& out) noexcept {
 U n{};if(!size(s,n)||i>=n)return false;
 out={i/(s.y*s.z),(i/s.z)%s.y,i%s.z};return true;
}
constexpr bool same(Shape a,Shape b) noexcept {
 return a.rank==b.rank&&a.x==b.x&&a.y==b.y&&a.z==b.z;
}
template<unsigned Capacity>struct Array {
 static_assert(Capacity>0&&Capacity<=capacity_limit);
 Shape shape{};M::Scalar cell[Capacity]{};
};
// The names A/E/Q are reserved, not assigned physical meanings.
// B/C/D each have independently stored array values on a common shape.
template<unsigned Capacity>struct Axes {
 U source{},frame{},unit{};
 Array<Capacity> B{},C{},D{};
};
template<unsigned Capacity>struct Sample {
 Coordinate at{};U flat{};M::Operand vector{};
};
template<unsigned Capacity>constexpr Status sample(const Axes<Capacity>& a,Coordinate c,Sample<Capacity>& out) noexcept {
 U n{},i{};
 if(!a.source||!a.frame||!a.unit||!same(a.B.shape,a.C.shape)||!same(a.B.shape,a.D.shape)||
 !size(a.B.shape,n)||n>Capacity||!index(a.B.shape,c,i))return Status::REJECTED;
 M::Six s{a.source,a.frame,a.unit,{}};
 for(unsigned k=0;k<6;++k)s.lane[k].d=1;
 s.lane[1]=a.B.cell[i];s.lane[2]=a.C.cell[i];s.lane[3]=a.D.cell[i];
 M::Selection v{};
 if(!M::select(s,{{1,2,3}},v))return Status::HOLD;
 out={c,i,v.selected};return Status::PASS;
}
// NORP planning coordinates, not a new definition of the historical
// ZED/CALCI/CALCU composition. Nine ordered pairs or 27 ordered triples.
enum class Differential:unsigned {dA,dB,dC};
struct Pair {Differential first{},second{};};
struct Triple {Differential first{},second{},third{};};
constexpr bool pair(unsigned k,Pair& out) noexcept {
 if(k>=9)return false;
 out={static_cast<Differential>(k/3),static_cast<Differential>(k%3)};return true;
}
constexpr bool triple(unsigned k,Triple& out) noexcept {
 if(k>=27)return false;
 out={static_cast<Differential>(k/9),static_cast<Differential>((k/3)%3),static_cast<Differential>(k%3)};return true;
}
enum class Sign:unsigned {NEGATIVE,ZERO,POSITIVE};
struct SquareWitness {M::Scalar source{},positive{};Sign sign{};bool defined{};};
// Explicit scalar mapping only: 1/(n/d)^2=d^2/n^2. Not sign recovery,
// not a force law. Preserve original sign and reject zero as singular.
constexpr Status inverse_square(M::Scalar s,SquareWitness& out) noexcept {
 if(!s.d||s.d>static_cast<U>(M::limit)||s.n<-M::limit||s.n>M::limit)return Status::REJECTED;
 SquareWitness w{};w.source=s;
 w.sign=s.n<0?Sign::NEGATIVE:s.n>0?Sign::POSITIVE:Sign::ZERO;
 if(!s.n){out=w;return Status::HOLD;}
 const U d=s.d*s.d,n=static_cast<U>(s.n*s.n),g=M::gcd(d,n);
 w.positive={static_cast<I>(d/g),n/g};w.defined=true;out=w;return Status::PASS;
}
struct Cancellation {
 M::RationalVector before{},after{};
 U dA{},dB{},dC{},factor{};bool released_AB{};
};
// dA/dB/dC here are R11 denominators, not calculus derivatives.
// Release only if every numerator is divisible by the exact factor.
constexpr Status cancel_AB(const M::Report& proof,Cancellation& out) noexcept {
 if(!M::audit(proof))return Status::REJECTED;
 Cancellation z{};z.before=z.after=proof.nested;
 z.dA=proof.a.value.d;z.dB=proof.b.value.d;z.dC=proof.c.value.d;
 z.factor=z.dA*z.dB;
 if(z.before.d!=z.factor*z.dC)return Status::HOLD;
 const I f=static_cast<I>(z.factor);
 for(unsigned i=0;i<3;++i)if(z.before.n.x[i]%f){out=z;return Status::HOLD;}
 for(unsigned i=0;i<3;++i)z.after.n.x[i]=z.before.n.x[i]/f;
 z.after.d=z.dC;z.released_AB=true;out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
