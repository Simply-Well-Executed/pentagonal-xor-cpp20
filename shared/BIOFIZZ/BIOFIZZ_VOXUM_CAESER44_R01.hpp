/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_NORP_SHUNT_TENSOR_R01.hpp"
// Pre-JUT LAB routing adapter only. Payload and provenance are opaque.
namespace SWE::BIOFIZZ::VOXUM_CAESER44_R01 {
namespace T=::SWE::BIOFIZZ::NORP_SHUNT_TENSOR_R01;
using U=T::U;using Vec9a=T::Vec9a;
inline constexpr U FINGERS=10ULL,STEPS=44ULL;
enum class Role:U {
 palm_purple=0ULL,palm_proxy=1ULL,palm_aligator=2ULL,
 palm_child=3ULL,palm_crocodile=4ULL,
 oliv_1=5ULL,oliv_2=6ULL,oliv_3=7ULL,oliv_4=8ULL,oliv_5=9ULL
};
struct Finger {
 Role role{}; U source{}; bool present{}; Vec9a payload{};
 constexpr bool operator==(const Finger&)const noexcept=default;
};
struct Ground {
 U source{},word{}; bool present{};
 constexpr bool operator==(const Ground&)const noexcept=default;
};
struct Frame {
 Finger finger[FINGERS]{}; Ground ground{};
 constexpr bool operator==(const Frame&)const noexcept=default;
};
namespace detail {
// Alternating order: PALM1 OLIV1 OLIV2 PALM2 PALM3 OLIV3
//                    OLIV4 PALM4 PALM5 OLIV5.
// GROUND is not a moving finger. Role IDs never change.
inline constexpr U route[FINGERS]={0ULL,5ULL,6ULL,1ULL,2ULL,7ULL,8ULL,3ULL,4ULL,9ULL};
constexpr U at(U slot,U phase) noexcept {return route[(slot+phase)%FINGERS];}
}
constexpr bool roll(const Frame& canonical,U steps,Frame& out) noexcept {
 for(U i=0ULL;i<FINGERS;++i)
  if(static_cast<U>(canonical.finger[i].role)!=i)return false;
 const U phase=steps%FINGERS;
 Frame next{};next.ground=canonical.ground;
 for(U i=0ULL;i<FINGERS;++i)next.finger[i]=canonical.finger[detail::at(i,phase)];
 out=next;return true;
}
constexpr bool unroll(const Frame& rolled,U steps,Frame& out) noexcept {
 const U phase=steps%FINGERS;Frame next{};next.ground=rolled.ground;
 for(U i=0ULL;i<FINGERS;++i){
  const U role=detail::at(i,phase);
  if(static_cast<U>(rolled.finger[i].role)!=role)return false;
  next.finger[role]=rolled.finger[i];
 }
 out=next;return true;
}
constexpr bool caeser44(const Frame& canonical,Frame& out) noexcept {
 return roll(canonical,STEPS,out);
}
constexpr bool uncaeser44(const Frame& rolled,Frame& out) noexcept {
 return unroll(rolled,STEPS,out);
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
