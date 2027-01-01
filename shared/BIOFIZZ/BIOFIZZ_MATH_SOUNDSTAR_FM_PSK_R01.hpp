/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::BIOFIZZ::MATH_SOUNDSTAR_FM_PSK_R01 {
using W=long long;using U=unsigned long long;
static_assert(sizeof(W)==8&&sizeof(U)==8);
inline constexpr U RATE=48000ULL,TURN=384000ULL,QUART=48000ULL;
inline constexpr W HALF=192000LL;
struct Clock {U index{},phase{};};
struct Command {W carrier_hz{},deviation_hz{};U key{};};
struct Sample {U phase{};W sine_n{},sine_d{},pcm{},residual_n{};};
struct Witness {
 Clock before{},after{};Command command{};W fm_hz{};
 Sample reference{},shadow{};
};
// Bhaskara-type rational sine approximation on each half turn; not exact sine.
// Direct PCM16 rounding once, nearest with ties to odd. Exact phase and rational
// approximation retained separately from quantized amplitude.
constexpr bool render(U phase,Sample& out) noexcept {
 if(phase>=TURN)return false;
 const bool neg=phase>=U(HALF);
 const W x=W(phase%U(HALF)),p=x*(HALF-x);
 const W d=5LL*HALF*HALF-4LL*p,n=(neg?-16LL:16LL)*p;
 const W scaled=n*(n<0LL?32768LL:32767LL);
 const W mag=scaled<0LL?-scaled:scaled;
 W q=mag/d;const W r=mag%d;
 if(2LL*r>d||(2LL*r==d&&q%2LL==0LL))++q;
 if(scaled<0LL)q=-q;
 out={phase,n,d,q,scaled-q*d};return true;
}
// Sample at current phase, advance afterward. FM changes phase increment;
// 8-PSK selects a separate phase offset without resetting accumulator.
// The shadow is a phase-shifted copy, not a physical reflection or delay line.
constexpr bool step(Clock before,Command c,Witness& out) noexcept {
 if(before.phase>=TURN||before.index==~U(0)||c.key>7ULL||
    (c.carrier_hz!=110LL&&c.carrier_hz!=220LL&&c.carrier_hz!=440LL&&c.carrier_hz!=880LL)||
    c.deviation_hz< -12000LL||c.deviation_hz>12000LL)return false;
 const W f=c.carrier_hz+c.deviation_hz;
 if(f<=0LL||f>=24000LL)return false;
 Witness w{};w.before=before;w.command=c;w.fm_hz=f;
 w.after={before.index+1ULL,(before.phase+8ULL*U(f))%TURN};
 if(!render(before.phase,w.reference)||!render((before.phase+QUART*c.key)%TURN,w.shadow))return false;
 out=w;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
