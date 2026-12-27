/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "VECTORLONGA_NORP_PROXY_R13.hpp"
namespace SWE::VECTORLONGA_NGUYENWANG_R14 {
namespace N=VECTORLONGA_NORP_PROXY_R13;
namespace M=N::M;
using Status=N::Status;using Scalar=N::Scalar;using I=N::I;
inline constexpr unsigned none=9;
enum class Move:unsigned {NONE,DECREASE_D,INCREASE_B};
enum class Outcome:unsigned {NO_UNIQUE_MINUS_ONE,NO_ELIGIBLE_NEIGHBOR,ZERO_BOUNDARY,POSITIVE_BOUNDARY};
struct Report {
 N::Slice source{};
 unsigned anchor=none,down=none,up=none,chosen=none,next_positive=none;
 Move move=Move::NONE;
 Outcome outcome=Outcome::NO_UNIQUE_MINUS_ONE;
};
// Called only after R13 validates bounded operands.
constexpr bool less(Scalar a,Scalar b) noexcept {
 return a.n*static_cast<I>(b.d)<b.n*static_cast<I>(a.d);
}
// Fixed C; flat 1D canonical records: k=3*b_index+d_index.
// Strictly increasing numeric candidate axes required. No hidden sorting.
constexpr Status evaluate(const N::SliceInput& in,Report& out) noexcept {
 Report z{};const auto status=N::slice(in,z.source);
 if(status!=Status::PASS)return status;
 for(unsigned i=1;i<3;++i)
  if(!less(in.B[i-1],in.B[i])||!less(in.D[i-1],in.D[i]))return Status::REJECTED;
 if(z.source.negative!=1){out=z;return Status::HOLD;}
 unsigned k=0;
 for(;k<9;++k)if(z.source.cell[k].sign==N::A::Sign::NEGATIVE)break;
 if(k==9||!M::same(z.source.cell[k].purple,{-1,1})){out=z;return Status::HOLD;}
 z.anchor=k;
 if(k%3>0)z.down=k-1;
 if(k/3<2)z.up=k+3;
 // Zero is an eligible recovery boundary, not a positive number.
 const bool d=z.down!=none&&z.source.cell[z.down].purple.n>=0;
 const bool b=z.up!=none&&z.source.cell[z.up].purple.n>=0;
 if(!d&&!b){z.outcome=Outcome::NO_ELIGIBLE_NEIGHBOR;out=z;return Status::HOLD;}
 z.chosen=d?z.down:z.up;z.move=d?Move::DECREASE_D:Move::INCREASE_B;
 const auto n=z.source.cell[z.chosen].purple.n;
 z.outcome=n==0?Outcome::ZERO_BOUNDARY:Outcome::POSITIVE_BOUNDARY;
 // Diagnostic lookahead only, not another selected transition.
 if(n>0)z.next_positive=z.chosen;
 else if(d&&z.chosen%3>0&&z.source.cell[z.chosen-1].purple.n>0)z.next_positive=z.chosen-1;
 else if(!d&&z.chosen/3<2&&z.source.cell[z.chosen+3].purple.n>0)z.next_positive=z.chosen+3;
 out=z;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
