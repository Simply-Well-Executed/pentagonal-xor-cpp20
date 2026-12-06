/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace swe::cosmics::hereao {
enum class Phase : unsigned char { active, contained, terminated };
enum class Action : unsigned char { yield, contain, terminate };
struct State { unsigned capacity, active, returned; Phase phase; };
constexpr bool integrity(State s) noexcept {
 return s.active<=s.capacity && s.returned==s.capacity-s.active &&
 (s.phase==Phase::active || ((s.phase==Phase::contained||s.phase==Phase::terminated)&&s.active==0u));
}
constexpr bool fusion(State& s,Action a,unsigned n=0u) noexcept {
 if(!integrity(s)||s.phase!=Phase::active)return false;
 State next=s;
 switch(a){
 case Action::yield: if(n>s.active)return false; next.active-=n;next.returned+=n;break;
 case Action::contain: case Action::terminate:
 if(n)return false;next.active=0;next.returned=s.capacity;
 next.phase=a==Action::contain?Phase::contained:Phase::terminated;break;
 default:return false;
 }
 if(!integrity(next))return false;
 s=next;return true;
}
constexpr bool star_flight() noexcept {
 State s{100,100,0,Phase::active};
 return fusion(s,Action::yield,100)&&fusion(s,Action::terminate)&&
 s.phase==Phase::terminated&&s.returned==100&&!fusion(s,Action::yield)&&integrity(s);
}
static_assert(star_flight());
}
