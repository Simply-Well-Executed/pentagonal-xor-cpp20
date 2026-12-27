/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_ABC_R33.hpp"
// R34: immutable compile-time catalogs; request-dependent state stays local.
namespace SWE::BOOLEANSTAR_STATIC_R34 {
namespace C=BOOLEANSTAR_ABC_R33;
using C::I;using C::U;using C::Ratio;using C::Status;
inline constexpr unsigned max_bound=64,fraction_count=2519,entities=64;
struct Fractions {
 Ratio value[fraction_count]{};
 unsigned row_start[max_bound+1]{},prefix[max_bound+1][max_bound+1]{};
 unsigned count{};
};
consteval Fractions make_fractions() {
 Fractions t{};
 for(unsigned n=1;n<=max_bound;++n){
  t.row_start[n]=t.count;
  for(unsigned d=1;d<=max_bound;++d){
   const bool ok=C::gcd(n,d)==1;
   t.prefix[n][d]=t.prefix[n][d-1]+(ok?1u:0u);
   if(ok)t.value[t.count++]={static_cast<I>(n),d};
  }
 }
 return t;
}
struct Fixed {
 C::PiArrangement pi[48]{};C::JigChoice jig[3][6]{};
 C::Address address[entities]{};bool verified{};
};
consteval Fixed make_fixed() {
 Fixed t{};bool ok=true;
 for(unsigned i=0;i<48;++i)if(C::pi_arrange(C::pi_seed,i/8,i%8,t.pi[i])!=Status::PASS)ok=false;
 for(unsigned i=0;i<3;++i)for(unsigned j=0;j<6;++j)
  if(C::jig_select(static_cast<C::Family>(i),j,t.jig[i][j])!=Status::PASS)ok=false;
 for(unsigned i=0;i<entities;++i){unsigned back{};
  if(!C::decode(i,t.address[i])||!C::encode(t.address[i],back)||back!=i)ok=false;}
 t.verified=ok;return t;
}
struct Static {
 inline static constexpr Fractions fractions=make_fractions();
 inline static constexpr Fixed fixed=make_fixed();
};
static_assert(Static::fractions.count==fraction_count&&Static::fixed.verified);
static_assert(sizeof(Fractions)+sizeof(Fixed)<131072u);
constexpr Status fraction(unsigned bound,unsigned ordinal,Ratio& out) noexcept {
 if(!bound||bound>max_bound)return Status::REJECTED;
 const auto& t=Static::fractions;
 if(bound==max_bound){if(ordinal>=t.count)return Status::HOLD;out=t.value[ordinal];return Status::PASS;}
 // Prefix counts skip rows without repeated GCDs; at most 64 rows.
 for(unsigned n=1;n<=bound;++n){
  const unsigned count=t.prefix[n][bound];
  if(ordinal<count){out=t.value[t.row_start[n]+ordinal];return Status::PASS;}
  ordinal-=count;
 }
 return Status::HOLD;
}
constexpr Status pi(const Ratio (&in)[3],unsigned order,unsigned mask,C::PiArrangement& out) noexcept {
 if(order>=6||mask>=8)return Status::REJECTED;
 bool seed=true;for(unsigned j=0;j<3;++j)if(!C::same(in[j],C::pi_seed[j]))seed=false;
 if(!seed)return C::pi_arrange(in,order,mask,out);
 out=Static::fixed.pi[order*8+mask];return Status::PASS;
}
constexpr Status jig(unsigned index,C::JigArrangement& out) noexcept {
 if(index>=216)return Status::REJECTED;
 C::JigArrangement t{};t.index=index;
 t.choice[0]=Static::fixed.jig[0][index/36];
 t.choice[1]=Static::fixed.jig[1][(index/6)%6];
 t.choice[2]=Static::fixed.jig[2][index%6];
 out=t;return Status::PASS;
}
struct Members {C::Member member[entities]{};unsigned evaluated{},count{};};
// Per request exactly twelve independent trig witnesses, not 192 evaluations.
// No static cache keyed by user, source, angle or mutable configuration.
constexpr Status members(U source,const Ratio (&t)[3],Members& out) noexcept {
 if(!source)return Status::REJECTED;
 C::TrigWitness w[3][4]{};
 for(unsigned j=0;j<3;++j)for(unsigned k=0;k<4;++k){
  const auto s=C::trig(static_cast<C::Family>(j),k>=2?C::Mode::VAMPIRE:C::Mode::GOLDEN,(k&1u)!=0,t[j],w[j][k]);
  if(s!=Status::PASS)return s;
 }
 Members r{};r.evaluated=12;
 for(unsigned i=0;i<entities;++i){
  auto& m=r.member[i];m.id={source,i+1,i==63};m.address=Static::fixed.address[i];
  m.axis[0]=w[0][m.address.x];m.axis[1]=w[1][m.address.y];m.axis[2]=w[2][m.address.z];++r.count;
 }
 out=r;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
