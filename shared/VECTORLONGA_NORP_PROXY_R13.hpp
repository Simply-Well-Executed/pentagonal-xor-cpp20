/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "VECTORLONGA_ARRI_R12.hpp"
namespace SWE::VECTORLONGA_NORP_PROXY_R13 {
namespace A=VECTORLONGA_ARRI_R12;
namespace M=A::M;
using U=M::U;using I=M::I;using Scalar=M::Scalar;using Status=M::Status;
struct Input {U source{},frame{},unit{};Scalar B{},C{},D{};};
struct Proof {Input input{};Scalar proxy{},purple{},reference{};A::Sign sign{};};
constexpr bool valid(Scalar a) noexcept {
 return a.d&&a.d<=static_cast<U>(M::limit)&&a.n>=-M::limit&&a.n<=M::limit;
}
// Internal arithmetic only; caller supplies proven bounds, d>0.
constexpr Scalar reduce(I n,U d) noexcept {
 const U a=static_cast<U>(n<0?-n:n),g=M::gcd(a,d);
 return {n/static_cast<I>(g),d/g};
}
constexpr Status evaluate(const Input& in,Proof& out) noexcept {
 if(!in.source||!in.frame||!in.unit||!valid(in.B)||!valid(in.C)||!valid(in.D))
  return Status::REJECTED;
 const auto b=in.B,c=in.C,d=in.D;
 const I bd=static_cast<I>(b.d),cd=static_cast<I>(c.d),dd=static_cast<I>(d.d);
 Proof z{};z.input=in;
 // SUPINE: subvert D against the C proxy first, then add B.
 z.proxy=reduce(c.n*dd-d.n*cd,c.d*d.d);
 z.purple=reduce(b.n*static_cast<I>(z.proxy.d)+z.proxy.n*bd,b.d*z.proxy.d);
 // ALPINE: independently expand on the original common denominator.
 z.reference=reduce(b.n*cd*dd+c.n*bd*dd-d.n*bd*cd,b.d*c.d*d.d);
 if(!M::same(z.purple,z.reference))return Status::HOLD;
 z.sign=z.purple.n<0?A::Sign::NEGATIVE:z.purple.n>0?A::Sign::POSITIVE:A::Sign::ZERO;
 out=z;return Status::PASS;
}
constexpr bool audit(const Proof& p) noexcept {
 Proof z{};
 return evaluate(p.input,z)==Status::PASS&&M::same(z.proxy,p.proxy)&&
 M::same(z.purple,p.purple)&&M::same(z.reference,p.reference)&&z.sign==p.sign;
}
// Nine ordered B,D candidate pairs for one explicitly selected C.
// Not a reduction of 27 independent inputs to nine without assumptions.
struct SliceInput {U source{},frame{},unit{},proxy_id{};Scalar B[3]{},C{},D[3]{};};
struct Slice {SliceInput input{};Proof cell[9]{};unsigned negative{},zero{},positive{};};
constexpr Status slice(const SliceInput& in,Slice& out) noexcept {
 if(!in.proxy_id)return Status::REJECTED;
 Slice z{};z.input=in;
 for(unsigned k=0;k<9;++k){
  const auto s=evaluate({in.source,in.frame,in.unit,in.B[k/3],in.C,in.D[k%3]},z.cell[k]);
  if(s!=Status::PASS)return s;
  switch(z.cell[k].sign){
   case A::Sign::NEGATIVE:++z.negative;break;
   case A::Sign::ZERO:++z.zero;break;
   case A::Sign::POSITIVE:++z.positive;break;
  }
 }
 out=z;return Status::PASS;
}
struct ArrayProof {A::Shape shape{};A::Coordinate at{};U flat{};Proof arithmetic{};};
template<unsigned Capacity>constexpr Status sample(const A::Axes<Capacity>& a,A::Coordinate c,ArrayProof& out) noexcept {
 U n{},i{};
 if(!A::same(a.B.shape,a.C.shape)||!A::same(a.B.shape,a.D.shape)||
 !A::size(a.B.shape,n)||n>Capacity||!A::index(a.B.shape,c,i))return Status::REJECTED;
 ArrayProof z{};z.shape=a.B.shape;z.at=c;z.flat=i;
 const auto s=evaluate({a.source,a.frame,a.unit,a.B.cell[i],a.C.cell[i],a.D.cell[i]},z.arithmetic);
 if(s!=Status::PASS)return s;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
