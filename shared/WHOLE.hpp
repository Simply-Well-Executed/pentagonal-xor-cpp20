/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::WHOLE {
using U=unsigned long long;
// True is the identity for conjunction, not a default observation.
inline constexpr bool START_TRUE=true;
enum class STATE:unsigned char {UNKNOWN,NO,YES,INVALID};
struct MASK {U required,known,positive;};
constexpr bool VALID(MASK x) noexcept {
 return !(x.known&~x.required)&&!(x.positive&~x.known);
}
constexpr STATE RECONCILE(MASK x) noexcept {
 if(!VALID(x))return STATE::INVALID;
 if(x.known&~x.positive)return STATE::NO;
 if(x.required&~x.known)return STATE::UNKNOWN;
 return STATE::YES;
}
constexpr bool QUALIFY(MASK x) noexcept {
 return x.required!=0&&RECONCILE(x)==STATE::YES;
}
constexpr bool AND(const bool* values,unsigned count) noexcept {
 bool result=START_TRUE;
 for(unsigned i=0;i<count&&result;++i)result=values[i];
 return result;
}
constexpr STATE REFERENCE(MASK x) noexcept {
 if(!VALID(x))return STATE::INVALID;
 bool all=true,missing=false;
 for(unsigned i=0;i<64;++i){
  const U b=1ULL<<i;
  if(x.required&b){
   if(!(x.known&b))missing=true;
   else all=all&&bool(x.positive&b);
  }
 }
 return !all?STATE::NO:missing?STATE::UNKNOWN:STATE::YES;
}
constexpr bool CHECK() noexcept {
 for(U r=0;r<16;++r)for(U k=0;k<16;++k)for(U p=0;p<16;++p)
  if(RECONCILE({r,k,p})!=REFERENCE({r,k,p}))return false;
 return true;
}
static_assert(CHECK());
static_assert(RECONCILE({0,0,0})==STATE::YES&&!QUALIFY({0,0,0}));
static_assert(RECONCILE({1,0,0})==STATE::UNKNOWN);
static_assert(RECONCILE({1,1,0})==STATE::NO);
static_assert(QUALIFY({1,1,1}));
static_assert(RECONCILE({1,0,1})==STATE::INVALID);
static_assert(QUALIFY({1ULL<<63,1ULL<<63,1ULL<<63}));
inline constexpr bool NATIVE_QUALIFIED=false;
}
