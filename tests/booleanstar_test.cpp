/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BOOLEANSTAR.hpp"
namespace s=swe::geometry::booleanstar;
constexpr bool fixtures(){
 using O=s::OP;using S=s::STATUS;
 constexpr s::STEP steps[9]={{O::XAND,true,true},{O::XOR,true,true},{O::OR,false,true},{O::AND,true,true},{O::NOP,false,false},{O::XNOR,false,true},{O::XOR,true,true},{O::AND,true,true},{O::XAND,false,true}};
 const auto t=s::chain(false,steps,9);
 if(t.completed!=9||t.result.status!=S::READY||t.result.value)return false;
 constexpr bool expected[9]={false,true,true,true,true,false,true,true,false};
 for(unsigned i=0;i<9;++i)if(t.after[i]!=expected[i]||t.before[i]!=(i?expected[i-1]:false))return false;
 constexpr O unresolved[]={O::XORP,O::QUARAN,O::QUARAM,O::QUAREN};
 for(auto op:unresolved){s::STEP x{op,true,true};if(s::chain(true,&x,1).result.status!=S::HOLD)return false;}
 s::STEP missing{O::OR,false,false};
 return s::chain(true,&missing,1).result.status==S::HOLD&&s::chain(false,steps,10).result.status==S::INVALID&&s::chain(false,nullptr,1).result.status==S::INVALID;
}
static_assert(fixtures());
int main(){return fixtures()&&s::verify()?0:1;}
