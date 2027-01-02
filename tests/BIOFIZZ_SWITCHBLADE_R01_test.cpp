/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_SWITCHBLADE_R01.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace S=GLONASS::BIOFIZZ::SWITCHBLADE_R01;
constexpr bool fixture(){
 S::Context c{7,8,9,S::D::Kind::SCALAR,S::AUTO};
 S::Ratio a{},b{};S::Receipt x{},y{};
 if(S::eval(c,S::Op::ADD,{1,6},{1,15},a,x)!=S::Status::PASS||x.route!=S::DAGGER)return false;
 c.policy=S::INDUCE_SWITCHBLADE;
 if(S::eval(c,S::Op::ADD,{1,6},{1,15},b,y)!=S::Status::PASS||y.route!=S::SWITCHBLADE_WIDE||
 a.n!=b.n||a.d!=b.d||y.label!=S::D::wide_label)return false;
 return S::SWITCHBLADE(c,S::Op::ADD,S::Reason::INDUCED)==S::Status::PASS&&
 S::eval(c,S::Op::DIV,{1,1},{0,1},b,y)==S::Status::REJECTED&&b.n==a.n&&b.d==a.d;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
