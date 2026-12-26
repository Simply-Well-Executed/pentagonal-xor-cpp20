/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "longa_vectoring.hpp"
#include "longa_vectoring_r11.hpp"
// Optional legacy interoperability ONLY. Inherits TOOLONG dynamic/STD
// dependencies. Not part of the bounded STD-free runtime.
namespace SWE::VECTORING_LEGACY_BRIDGE_R11 {
namespace M=::SWE::VECTORLONGA_R11;
namespace Old=::SWE::VECTORING;
namespace Native=::SWE::VECTORING_R11;
// Exact bounded import by ordered comparison; never truncate a limb,
// convert through floating point or round a fraction. Legacy allocation
// exceptions propagate under the original TOOLONG contract.
inline bool integer(const swe::toolong& x,M::I& out) {
 if(x<swe::toolong{-M::limit}||x>swe::toolong{M::limit})return false;
 M::I lo=-M::limit,hi=M::limit;
 while(lo<hi){
  const M::I mid=lo+(hi-lo)/2;
  if(x>swe::toolong{mid})lo=mid+1;else hi=mid;
 }
 if(x!=swe::toolong{lo})return false;
 out=lo;return true;
}
inline bool import(const Old::VECTOR& source,M::U id,M::U frame,M::U unit,M::Six& out) {
 if(!id||!frame||!unit)return false;
 M::Six z{id,frame,unit,{}};
 for(unsigned i=0;i<Old::COUNT;++i){
  M::I n=0,d=0;
  if(!integer(source.lane[i].numerator(),n)||!integer(source.lane[i].denominator(),d)||d<=0)return false;
  z.lane[i]={n,static_cast<M::U>(d)};
 }
 out=z;return true;
}
}
