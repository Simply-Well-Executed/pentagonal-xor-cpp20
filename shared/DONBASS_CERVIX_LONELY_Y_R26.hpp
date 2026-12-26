/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_COREAO_R25.hpp"
// CERVIX and LONELY_Y are local geometric/controller labels only.
namespace SWE::DONBASS::BUF33::CERVIX_R26 {
namespace C=::SWE::DONBASS::BUF33::COREAO_R25;
namespace V=C::V;
namespace R=C::R;
using I=long long;using U=unsigned long long;
static_assert(sizeof(I)==8&&sizeof(U)==8);
inline constexpr unsigned R_DEPTH_MILLIINCH=5000;
enum class PROFILE:unsigned { GRID65335,SIGNED32,SIGNED64 };
struct XYZ { I x{},y{},z{}; };
constexpr bool equal(XYZ a,XYZ b) noexcept {
 return a.x==b.x&&a.y==b.y&&a.z==b.z;
}
constexpr bool admitted(I v,PROFILE p) noexcept {
 if(p==PROFILE::GRID65335)return v>=-65335&&v<=65335;
 if(p==PROFILE::SIGNED32)return v>=-2147483647LL-1&&v<=2147483647LL;
 return p==PROFILE::SIGNED64;
}
constexpr bool admitted(XYZ p,PROFILE profile) noexcept {
 return admitted(p.x,profile)&&admitted(p.y,profile)&&admitted(p.z,profile);
}
constexpr U magnitude(I v) noexcept {return v<0?U(-(v+1))+1:U(v);}
using NAT=R::NAT<4>;
enum class STATUS:unsigned { EXACT,INVALID,SINGULAR,CAPACITY,O_LIMIT,HOLD,MISMATCH };
constexpr STATUS addition(C::BUDGET& budget,const NAT& a,const NAT& b,NAT& out) noexcept {
 C::RESULT<4> r{};const auto s=C::execute(budget,C::OP::ADD,a,b,r);
 if(s==C::STEP::O_LIMIT)return STATUS::O_LIMIT;
 if(s!=C::STEP::EXACT)return STATUS::CAPACITY;
 out=r.value;return STATUS::EXACT;
}
// Shift-and-add square, charging each wide addition to the same COREAO budget.
// No scalar or matrix multiplication; |v|<=2^63.
constexpr STATUS square(C::BUDGET& budget,I v,NAT& out) noexcept {
 U k=magnitude(v);NAT factor{},sum{};
 if(!R::import(k,factor))return STATUS::CAPACITY;
 while(k){
  if(k&1u){auto s=addition(budget,sum,factor,sum);if(s!=STATUS::EXACT)return s;}
  k>>=1;
  if(k){auto s=addition(budget,factor,factor,factor);if(s!=STATUS::EXACT)return s;}
 }
 out=sum;return STATUS::EXACT;
}
struct FIELD {
 XYZ source{};PROFILE profile{PROFILE::GRID65335};
 NAT radius_squared{};R::RATIONAL<4> reciprocal{};
};
constexpr STATUS inverse_square(C::BUDGET& budget,XYZ p,PROFILE profile,FIELD& out) noexcept {
 if(budget.stopped())return STATUS::O_LIMIT;
 if(!admitted(p,profile))return STATUS::INVALID;
 if(!p.x&&!p.y&&!p.z)return STATUS::SINGULAR;
 NAT total{};
 const I axis[3]={p.x,p.y,p.z};
 for(I a:axis){
  NAT q{};auto s=square(budget,a,q);if(s!=STATUS::EXACT)return s;
  s=addition(budget,total,q,total);if(s!=STATUS::EXACT)return s;
 }
 // Three squares <=3*2^126 <2^128. Exact 1/r^2, not rounded integer division.
 FIELD f{};f.source=p;f.profile=profile;f.radius_squared=total;
 f.reciprocal.numerator=R::one<4>();f.reciprocal.denominator=total;
 if(!R::accounting(f.reciprocal))return STATUS::INVALID;
 out=f;return STATUS::EXACT;
}
// Y is an index component, not a unique key or a computed force.
struct LONELY_Y {
 V::ZED context{};V::VIEW view{};U point{};
 XYZ coordinate{};PROFILE profile{PROFILE::GRID65335};
};
constexpr bool valid(const LONELY_Y& k) noexcept {
 return V::valid(k.context)&&C::F::known_view(k.view)&&k.point&&admitted(k.coordinate,k.profile);
}
constexpr bool same(const LONELY_Y& a,const LONELY_Y& b) noexcept {
 return V::same(a.context,b.context)&&a.view==b.view&&a.point==b.point&&
 equal(a.coordinate,b.coordinate)&&a.profile==b.profile;
}
// One COREAO with a symbolic placement of the R/REASONABLE record.
struct CERVIX {
 C::COREAO coreao{};
 unsigned reasonable_depth_milliinch{R_DEPTH_MILLIINCH};
};
constexpr bool placement(const CERVIX& c) noexcept {
 return c.reasonable_depth_milliinch==R_DEPTH_MILLIINCH&&V::J::consistent(c.coreao.reasonable);
}
struct PHASE {
 LONELY_Y key{};U phase{},generation{},last_record{};
};
struct JOURNAL_RECEIPT {
 LONELY_Y key{};U from{},to{},generation{},predecessor{},record{};
};
struct TRANSITION { PHASE before{},after{};JOURNAL_RECEIPT receipt{};FIELD field{}; };
// Abstract PostgreSQL-facing contract, no DB connection or authentication.
// Receipt is a caller assertion. Do not use as actual durable authority.
constexpr STATUS advance(const CERVIX& model,C::BUDGET& budget,
 PHASE& current,const JOURNAL_RECEIPT& receipt,TRANSITION& out) noexcept {
 const auto& core=model.coreao;
 C::REPORT report{};
 if(!placement(model)||!C::evaluate(core,budget,report)||!valid(current.key)||!current.phase||
    !current.generation||!current.last_record||!V::same(core.context,current.key.context))
  return STATUS::INVALID;
 if(report.state==C::STATE::O_LIMIT)return STATUS::O_LIMIT;
 if(report.state!=C::STATE::COMPLETE&&report.state!=C::STATE::DEGRADED)return STATUS::HOLD;
 if(current.phase==~U{0}||current.generation==~U{0})return STATUS::CAPACITY;
 if(!same(current.key,receipt.key)||receipt.from!=current.phase||
    receipt.to!=current.phase+1||receipt.generation!=current.generation+1||
    receipt.predecessor!=current.last_record||!receipt.record||
    receipt.record==current.last_record)return STATUS::MISMATCH;
 FIELD field{};auto s=inverse_square(budget,current.key.coordinate,current.key.profile,field);
 if(s!=STATUS::EXACT)return s;
 PHASE next{current.key,receipt.to,receipt.generation,receipt.record};
 TRANSITION t{current,next,receipt,field};out=t;current=next;return STATUS::EXACT;
}
inline constexpr bool POSTGRESQL_CONNECTED=false,DURABLE_JOURNAL_VERIFIED=false;
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
