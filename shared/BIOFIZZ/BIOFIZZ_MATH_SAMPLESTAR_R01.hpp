/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::BIOFIZZ::MATH_SAMPLESTAR_R01 {
using W=long long;using U=unsigned long long;
static_assert(sizeof(W)==8&&sizeof(U)==8);
inline constexpr U ALL=31ULL,RATE=48000ULL;
inline constexpr W FULL=1000000LL;
enum class State:U { hold=0ULL,pass=1ULL,fail=2ULL };
struct Gate {U observed{},passed{},failed{},missing{};State state{};};
// Five Boolean ligands in BIOFIZZ, Buf33, Vec9a, 6ndy, GGNORE order.
// Missing is not false evidence, and observed contradiction outranks missing.
constexpr bool pentagonal_and(U observed,U passed,Gate& out) noexcept {
 if(observed>ALL||passed>ALL||(passed&~observed))return false;
 const U failed=observed&~passed,missing=ALL&~observed;
 out={observed,passed,failed,missing,failed?State::fail:missing?State::hold:State::pass};
 return true;
}
struct Time {U n{},d{};};
struct Sample {
 W amplitude_millionths{},scale{},scaled_n{},pcm{},residual_n{};
 U index{},delay{},scheduled{},rate{};
 Time original_seconds{},scheduled_seconds{};
};
// Synthetic already-sampled input, not analog acquisition. Nearest, ties to odd.
// residual_n/FULL is quantization error in PCM counts (ideal minus rounded).
constexpr bool sample(W amplitude,U index,U delay,U rate,Sample& out) noexcept {
 if(amplitude< -FULL||amplitude>FULL||rate!=RATE||delay>~U(0)-index)return false;
 const W scale=amplitude<0LL?32768LL:32767LL;
 const W n=amplitude*scale,mag=n<0LL?-n:n;
 W q=mag/FULL;const W r=mag%FULL;
 if(2LL*r>FULL||(2LL*r==FULL&&q%2LL==0LL))++q;
 if(n<0LL)q=-q;
 if(q< -32768LL||q>32767LL)return false;
 const U scheduled=index+delay;
 out={amplitude,scale,n,q,n-q*FULL,index,delay,scheduled,rate,
 {index,rate},{scheduled,rate}};
 return true;
}
inline constexpr bool ANALOG_CAPTURE=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
