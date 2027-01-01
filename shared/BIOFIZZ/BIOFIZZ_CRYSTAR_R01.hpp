/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_FLEC_R09_SOUNDSTAR.hpp"
#include "BIOFIZZ_BM02_02_BIVOXUM_R01.hpp"
#include "../PRINTEXAS/PRINTEXAS_HYPERNION.hpp"
// CRYSTAR: synthetic bounded RSA arithmetic and diagnostic bridge, NEVER cryptographic key generation.
namespace SWE::BIOFIZZ::CRYSTAR_R01 {
namespace S=GLONASS::BIOFIZZ::FLEC_R09::SOUNDSTAR;
namespace B=BM02_02_BIVOXUM_R01;namespace R=B::R;
namespace H=PRINTEXAS::HYPERNION;
using W=B::W;using U=unsigned long long;
static_assert(sizeof(W)==8&&sizeof(U)==8);
struct Seed {U source{}; W coordinate{-1LL},prime{};};
struct Context {U generation{},profile_source{},salt_tag{}; S::PROFILE profile{}; unsigned observed{}; Seed a{},b{};};
struct Math {W p{},q{},n{},lambda{},e{},d{};};
enum class Status:W { profile_rejected,identity_rejected,arithmetic_rejected,disturbance_rejected,hypernion_rejected,candidate_only };
struct Report {Status status{Status::profile_rejected};Context context{};Math math{};B::Report bivoxum{};H::MODEL hypernion{};bool hypernion_ready{};};
constexpr bool prime(W x) noexcept {
 if(x<3LL||x>251LL||x%2LL==0LL)return false;
 for(W i=3LL;i*i<=x;i+=2LL)if(x%i==0LL)return false;
 return true;
}
namespace detail {
constexpr W gcd(W a,W b) noexcept {while(b){const W r=a%b;a=b;b=r;}return a;}
constexpr W pow(W a,W e,W n) noexcept {
 W r=1LL;while(e){if(e%2LL)r=r*a%n;a=a*a%n;e/=2LL;}return r;
}
constexpr bool state_valid(H::STATE s) noexcept {return s==H::STATE::UNKNOWN||s==H::STATE::PASS||s==H::STATE::FAIL;}
constexpr bool shape(const H::MODEL& h,U generation) noexcept {
 if(!generation||h.generation!=generation)return false;
 for(W i=0LL;i<5LL;++i){
  const auto& s=h.station[i];
  if(static_cast<W>(s.id)!=i+1LL)return false;
  const H::WITNESS all[]={s.p,s.q,s.pq,s.qq,s.pp,s.qqpps};
  for(const auto& w:all)if(!state_valid(w.state))return false;
 }
 return true;
}
}
constexpr bool math(W p,W q,W e,Math& out) noexcept {
 if(!prime(p)||!prime(q)||p==q)return false;
 const W g=detail::gcd(p-1LL,q-1LL);
 const W l=(p-1LL)/g*(q-1LL);
 if(e<=1LL||e>=l||detail::gcd(e,l)!=1LL)return false;
 // Modular extended Euclid: coefficient residues in [0,l), no signed overflow.
 W r0=l,r1=e,t0=0LL,t1=1LL;
 while(r1){const W k=r0/r1,r=r0%r1,t=(t0+l-(k*t1)%l)%l;r0=r1;r1=r;t0=t1;t1=t;}
 if(r0!=1LL||t0<=0LL||e*t0%l!=1LL)return false;
 out={p,q,p*q,l,e,t0};return true;
}
constexpr bool same(Math a,Math b) noexcept {
 return a.p==b.p&&a.q==b.q&&a.n==b.n&&a.lambda==b.lambda&&a.e==b.e&&a.d==b.d;
}
// Toy modular map only. Revalidate external tuple before modular arithmetic.
constexpr bool roundtrip(const Math& m,W message,W& cipher,W& restored) noexcept {
 Math check{};if(!math(m.p,m.q,m.e,check)||!same(check,m)||message<0LL||message>=m.n)return false;
 const W c=detail::pow(message,m.e,m.n),r=detail::pow(c,m.d,m.n);
 if(r!=message)return false;
 cipher=c;restored=r;return true;
}
constexpr Report crystallize(const Context& c,W e,const R::Input& source,const R::Witness& baseline,
 const R::Witness& observed,const H::MODEL& hypernion) noexcept {
 Report r{};
 if(!S::ready(c.profile,c.observed))return r;
 if(!c.generation||!c.profile_source||!c.a.source||!c.b.source||
    c.a.source==c.b.source||c.a.source==c.profile_source||c.b.source==c.profile_source||
    !B::valid_cell(c.a.coordinate)||!B::valid_cell(c.b.coordinate)||c.a.coordinate==c.b.coordinate){
  r.status=Status::identity_rejected;return r;}
 if(!math(c.a.prime,c.b.prime,e,r.math)){r.status=Status::arithmetic_rejected;return r;}
 r.bivoxum=B::bivoxum(source,baseline,observed,c.a.coordinate,c.b.coordinate);
 if(r.bivoxum.addresses.status!=B::Status::candidate_only){r.status=Status::disturbance_rejected;return r;}
 if(!detail::shape(hypernion,c.generation)){r.status=Status::hypernion_rejected;return r;}
 r.context=c;r.hypernion=hypernion;r.hypernion_ready=H::ready(hypernion);
 r.status=Status::candidate_only;return r;
}
inline constexpr bool SECURITY_QUALIFIED=false,NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
