/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Isolated L01 author reference only. No production selector or I/O.
namespace GLONASS::BIOFIZZ::DEBATE_L01 {
using U=unsigned long long;
using W=long long;
static_assert(sizeof(U)==8&&sizeof(W)==8&&~0ULL==0xffffffffffffffffULL);
enum class Presence:U { missing=0, present=1 };
enum class Kind:U { missing,zero,one,null_operand,invalid };
struct Token { Presence presence{}; U length{}; char bytes[4]{}; };
constexpr Kind decode(const Token& t) noexcept {
 if(t.presence==Presence::missing)return t.length==0ULL?Kind::missing:Kind::invalid;
 if(t.presence!=Presence::present||t.length==0ULL||t.length>4ULL)return Kind::invalid;
 if(t.length==1ULL&&t.bytes[0]=='0')return Kind::zero;
 if(t.length==1ULL&&t.bytes[0]=='1')return Kind::one;
 if(t.length==4ULL&&t.bytes[0]=='N'&&t.bytes[1]=='U'&&t.bytes[2]=='L'&&t.bytes[3]=='L')return Kind::null_operand;
 return Kind::invalid;
}
constexpr bool numeric(Kind k,U& out) noexcept {
 if(k==Kind::zero){out=0ULL;return true;}
 if(k==Kind::one){out=1ULL;return true;}
 return false;
}
constexpr const char* display(Kind k) noexcept {
 switch(k){case Kind::missing:return "ABSENT";case Kind::zero:return "0";
 case Kind::one:return "1";case Kind::null_operand:return "NULL";default:return "BAD_REQUEST";}
}
enum class OrbitStatus:U { missing,invalid,exact,discrepancy };
struct OrbitSample { Presence presence{}; W u2{},derivative2{}; };
// Exact dimensionless cardinal-phase witness. Never infers a missing sample.
constexpr OrbitStatus orbit(const OrbitSample& s,W& residual) noexcept {
 if(s.presence==Presence::missing)return OrbitStatus::missing;
 if(s.presence!=Presence::present||s.u2<1LL||s.u2>3LL||
 s.derivative2<-1LL||s.derivative2>1LL)return OrbitStatus::invalid;
 const W d=s.u2-2LL;
 const W e=d*d+s.derivative2*s.derivative2-1LL;
 residual=e;return e==0LL?OrbitStatus::exact:OrbitStatus::discrepancy;
}
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
