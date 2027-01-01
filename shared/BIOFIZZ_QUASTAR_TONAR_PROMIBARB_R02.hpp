/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_QUASTAR_TONAR_HEXIBITE_R01.hpp"
namespace SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02 {
namespace T=QUASTAR_TONAR_HEXIBITE_R01;
namespace C=T::C;namespace R=T::R;namespace A=T::A;namespace P=T::P;
using W=T::W;using U=T::U;using Ratio=T::Ratio;using Wireless=T::Wireless;
static_assert(sizeof(W)==8&&sizeof(U)==8);
enum class Flavor:U { banana=1ULL,coconut=2ULL,toast=3ULL };
enum class Taste:U { sweet=1ULL,savory=2ULL,tangy=3ULL };
struct Starstar {Wireless profile{};Ratio coefficient{};W arc_j{};Flavor flavor{};Taste taste{};bool taste_confirmed{};};
using Sensory=Starstar; // local alias; not legacy NETWORK_PRIME_INTEGRITY STARSTAR
constexpr bool starstar(Wireless p,Starstar& out) noexcept {
 Starstar s{};s.profile=p;
 if(!T::coefficient(p,s.coefficient))return false;
 switch(p){
 case Wireless::n:s.arc_j=666LL;s.flavor=Flavor::banana;s.taste=Taste::sweet;break;
 case Wireless::b:s.arc_j=999LL;s.flavor=Flavor::coconut;s.taste=Taste::savory;break;
 case Wireless::g:s.arc_j=1388LL;s.flavor=Flavor::toast;s.taste=Taste::tangy;break;
 default:return false;
 }
 out=s;return true;
}
enum class Operation:U { passive_k=1ULL,beacon_ka=2ULL };
struct Route {Operation mode{};T::PhaseRoute phase{};bool has_phase{};bool intentional_tx_model{};};
constexpr bool route(Operation mode,Wireless from,Wireless to,Route& out) noexcept {
 Route r{};r.mode=mode;
 if(mode==Operation::passive_k){if(U(from)||U(to))return false;}
 else if(mode==Operation::beacon_ka){
  if(!T::keysvinline(from,to,r.phase))return false;
  r.has_phase=true;r.intentional_tx_model=true;
 }else return false;
 out=r;return true;
}
inline constexpr char PASSIVE_NAME[]="PROMISCIOUS LISTENING";
inline constexpr char ACTIVE_NAME[]="BEACON";
inline constexpr char GEOMETRY[]="BUTTERFLY-HOP-SCOTCH";
inline constexpr char CAST_NAME[]="MAGIC MISSILE";
inline constexpr char SPECTRAL_NAME[]="PROMIBARB";
enum class Band:U { l=1ULL,s=2ULL,c=3ULL,x=4ULL,ku=5ULL,k=6ULL,ka=7ULL };
struct Range {Ratio low{},high{};};
struct Spectrum {Band source{};Range nominal{},glint{},jump{};};
constexpr bool spectrum(Band b,Spectrum& out) noexcept {
 constexpr W edges[8]={1LL,2LL,4LL,8LL,12LL,18LL,27LL,40LL};
 const U i=U(b);if(i<1ULL||i>7ULL)return false;
 const W l=edges[i-1ULL],h=edges[i];
 out={b,{{l,1LL},{h,1LL}},{{l,3LL},{h,3LL}},{{3LL*l,1LL},{3LL*h,1LL}}};return true;
}
// Exact signed-prime associates, bounded LAB domain; no physical negative frequency.
inline constexpr W PRIME_MAX=1000000LL;
constexpr bool prime(W p) noexcept {
 if(p<2LL||p>PRIME_MAX)return false;
 for(W d=2LL;d<=p/d;++d)if(p%d==0LL)return false;
 return true;
}
struct Duplex {W magnitude{},prine{},prime_negative{};Ratio tx{},rx{},tx_return{},rx_return{};};
constexpr bool duplex(W p,Duplex& out) noexcept {
 if(!prime(p))return false;
 // Separate original sign and scaling; 3p is not claimed prime.
 out={p,p,-p,{3LL*p,1LL},{-p,3LL},{3LL*p,3LL},{-3LL*p,3LL}};return true;
}
enum class Pole:U { north=1ULL,south=2ULL,east=3ULL,west=4ULL };
enum class Actor:U { buf33=1ULL,vec9a=2ULL,sixndy=3ULL };
struct Topology {Pole poles[3]{};Pole ground{};W x{},y{},h{};bool crosshair_aligned{};};
constexpr bool topology(const Pole (&p)[3],Topology& out) noexcept {
 for(U i=0ULL;i<3ULL;++i){
  if(U(p[i])<1ULL||U(p[i])>3ULL)return false;
  for(U j=0ULL;j<i;++j)if(p[i]==p[j])return false;
 }
 C::T::Tri tri{};if(!C::T::original(tri))return false;
 out={{p[0],p[1],p[2]},Pole::west,tri.x,tri.y,tri.hypotenuse,true};return true;
}
// Actor indices Buf33, Vec9a, 6ndy. Pole choice supplied, not fixed by model.
enum class Pulse:U { m_prine=1ULL,n_prime=2ULL };
struct PulseEvent {U source{},sequence{};Pulse pulse{};W signed_value{};};
struct Hop {U cycle{},source{};PulseEvent first{},second{};};
struct Aperture {Hop original{};U airgraps{};bool physical_timing_known{};};
constexpr bool butterfly(const Hop& h,const Duplex& d,Aperture& out) noexcept {
 if(!h.cycle||!h.source||!h.first.source||!h.second.source||
  h.source==h.first.source||h.source==h.second.source||h.first.source==h.second.source||
  !h.first.sequence||h.second.sequence<=h.first.sequence||h.second.sequence-h.first.sequence!=1ULL)return false;
 Duplex check{};if(!duplex(d.magnitude,check))return false;
 const auto valid=[&](PulseEvent e) constexpr noexcept {
  return (e.pulse==Pulse::m_prine&&e.signed_value==check.prine)||
    (e.pulse==Pulse::n_prime&&e.signed_value==check.prime_negative);
 };
 if(h.first.pulse==h.second.pulse||!valid(h.first)||!valid(h.second))return false;
 out={h,1ULL,false};return true;
}
// Raw reported settings; do not turn dBi into dBm or infer sign of 87.
inline constexpr W BULLHORN_REPORTED_MAGNITUDE_DBI=87LL;
inline constexpr bool BULLHORN_REPORTED_SIGN_CONFIRMED=false;
inline constexpr W BULLSEYE_REPORTED_DBI=-58LL;
inline constexpr W HYPOTHETICAL_HORN_RSSI_DBM=-87LL;
inline constexpr W HYPOTHETICAL_EYE_RSSI_DBM=-58LL;
inline constexpr bool XP_SETTINGS_VERIFIED=false;
enum class Target:U { bullseye=1ULL,bullhorn=2ULL,miss=3ULL };
constexpr bool classify(W residual,W tolerance,Target& out) noexcept {
 if(residual< -1000000000LL||residual>1000000000LL||tolerance<0LL||tolerance>1000000000LL)return false;
 const W magnitude=residual<0LL?-residual:residual;
 out=!magnitude?Target::bullseye:magnitude<=tolerance?Target::bullhorn:Target::miss;return true;
}
enum class Reference:U { unknown=0ULL,ground=1ULL,spike=2ULL,stumping=3ULL,jamming_reported=4ULL };
struct Power {W pw{};U source{};}; // picowatts, common declared measurement plane
struct PromibarbInput {
 U cycle{},protocol{},plane{},band{};Power signal{},carrier{},noise{},interference{};
 bool disjoint_signal_carrier{};Ratio threshold{}; // linear ratio; strictly greater
};
struct Promibarb {
 PromibarbInput source{};Ratio ratio{};bool ratio_available{},above{};
};
constexpr bool prominence(const PromibarbInput& in,Promibarb& out) noexcept {
 if(!in.cycle||!in.protocol||!in.plane||!in.band||
  in.threshold.n<1LL||in.threshold.n>1000000LL||in.threshold.d<1LL||in.threshold.d>1000000LL)return false;
 const Power p[4]={in.signal,in.carrier,in.noise,in.interference};
 for(U i=0ULL;i<4ULL;++i){
  if(!p[i].source||p[i].pw<0LL||p[i].pw>1000000000000LL)return false;
  for(U j=0ULL;j<i;++j)if(p[i].source==p[j].source)return false;
 }
 Promibarb w{};w.source=in;
 const W n=in.signal.pw+in.carrier.pw,d=in.noise.pw+in.interference.pw;
 // No double-counting carrier already included in signal power; no divide by zero.
 if(in.disjoint_signal_carrier&&d>0LL){
  w.ratio={n,d};w.ratio_available=true;
  // n,d <= 2e12; products <= 2e18, signed WIDE64.
  w.above=n*in.threshold.d>d*in.threshold.n;
 }
 out=w;return true;
}
enum class Integrity:U { unknown=0ULL,invalid=1ULL,declared_valid=2ULL };
struct Reception {
 U cycle{},source{},reference_source{},integrity_source{};Reference reference{};
 W residual{},tolerance{};PromibarbInput levels{};T::Frame frame{};Integrity integrity{};
};
struct Admission {Reception original{};Target target{};Promibarb prominence{};T::Payload decoded{};bool decoded_valid{},payload_eligible{};};
constexpr bool admit(const Reception& in,Admission& out) noexcept {
 if(!in.cycle||!in.source||in.cycle!=in.frame.cycle||in.cycle!=in.levels.cycle||
  U(in.reference)>4ULL||U(in.integrity)>2ULL||
  (in.reference==Reference::unknown?in.reference_source!=0ULL:!in.reference_source)||
  (in.integrity==Integrity::unknown?in.integrity_source!=0ULL:!in.integrity_source)||
  (in.reference_source&&in.reference_source==in.integrity_source)||
  in.source==in.reference_source||in.source==in.integrity_source)return false;
 Admission a{};a.original=in;
 if(!classify(in.residual,in.tolerance,a.target)||!prominence(in.levels,a.prominence))return false;
 a.decoded_valid=T::decode(in.frame,a.decoded);
 a.payload_eligible=a.target==Target::bullseye&&a.prominence.ratio_available&&a.prominence.above&&
  a.decoded_valid&&in.integrity==Integrity::declared_valid&&in.reference==Reference::ground;
 // Diagnostic eligibility only; declared integrity is not independently checked Ethernet FCS.
 out=a;return true;
}
struct Request {
 Operation operation{};Wireless from{},to{};W prime_magnitude{};Pole poles[3]{};
 Hop hop{};Reception reception{};T::RFInput energy{};
};
struct Witness {
 Request source{};Route route{};Duplex duplex{};Topology topology{};
 Aperture aperture{};Admission admission{};T::RFReport energy{};
 bool modeled_cast{},payload_eligible{};
};
constexpr bool evaluate(const Request& in,Witness& out) noexcept {
 Witness w{};w.source=in;
 if(in.hop.cycle!=in.reception.cycle||in.energy.cycle!=in.reception.cycle||
  !route(in.operation,in.from,in.to,w.route)||!duplex(in.prime_magnitude,w.duplex)||
  !topology(in.poles,w.topology)||!butterfly(in.hop,w.duplex,w.aperture)||
  !admit(in.reception,w.admission)||!T::rf(in.energy,w.energy))return false;
 // Passive listening may use powered RX electronics; no active TX modeled.
 const bool clean=w.energy.disposition==T::Disposition::review;
 w.payload_eligible=clean&&w.admission.payload_eligible;
 w.modeled_cast=w.route.intentional_tx_model&&w.payload_eligible;
 out=w;return true;
}
struct Assembly {C::Assembly prior{};Witness tonar{};bool payload_eligible{},modeled_cast{};};
constexpr bool bind(const A::Journal& journal,const R::E::Request& req,const P::Window& window,
 const R::ObjectInput& material,C::Grade grade,C::Scale scale,const Request& in,Assembly& out) noexcept {
 Assembly a{};
 if(in.reception.cycle!=material.cycle||!C::bind(journal,req,window,material,grade,scale,a.prior)||
  !evaluate(in,a.tonar))return false;
 const bool clean=a.prior.prior.prior.chronology.disposition==P::Disposition::model_ordered&&a.prior.amplifier.ledger_balanced;
 a.payload_eligible=clean&&a.tonar.payload_eligible;a.modeled_cast=clean&&a.tonar.modeled_cast;
 out=a;return true;
}
inline constexpr bool PHYSICAL_RF_VERIFIED=false,ETHERNET_FCS_IMPLEMENTED=false,
 NINE_DIMENSIONS_DEFINED=false,SIXNDY_NUMERIC_DEFINED=false,PHYSICAL_TIMING_DEFINED=false,
 NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
