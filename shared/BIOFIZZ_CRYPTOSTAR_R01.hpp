/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_MATH_CRYPTOSTAR_R01.hpp"
namespace SWE::BIOFIZZ::CRYPTOSTAR_R01 {
namespace M=MATH_CRYPTOSTAR_R01;using U=M::U;
enum class State:U { hold=0ULL,pass=1ULL,fail=2ULL };
struct Request {
 U operand_source{},modulus_source{},selector_source{},reference_source{};
 M::Pair<M::LIMBS> operands{};M::RSA4096 modulus{};
 U bit{},observed{};M::Pair<M::LIMBS> reference{};
};
struct Witness {
 Request source{};M::Quadratic<M::LIMBS> step{};
 State state{};bool arithmetic_available{},matches{},authorized{};
};
// Public, synthetic arithmetic only. Presence is explicit; never infer
// authentication, authorization, private key knowledge or secret recovery.
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 if(in.observed>15ULL||in.bit>1ULL)return false;
 const U ids[4]={in.operand_source,in.modulus_source,in.selector_source,in.reference_source};
 for(U i=0ULL;i<4ULL;++i){
  if(!ids[i])return false;
  for(U j=0ULL;j<i;++j)if(ids[i]==ids[j])return false;
 }
 Witness w{};w.source=in;
 if((in.observed&7ULL)!=7ULL){out=w;return true;}
 if(!M::one_step(in.operands,in.modulus,in.bit,w.step))return false;
 w.arithmetic_available=true;
 if(in.observed&8ULL){
  if(!M::less(in.reference.x,in.modulus)||!M::less(in.reference.y,in.modulus))return false;
  w.matches=M::equal(w.step.after.x,in.reference.x)&&M::equal(w.step.after.y,in.reference.y);
  w.state=w.matches?State::pass:State::fail;
 }
 out=w;return true;
}
inline constexpr bool PRIVATE_KEY_RECOVERY=false,AUTHENTICATION=false,
 CONSTANT_TIME=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
