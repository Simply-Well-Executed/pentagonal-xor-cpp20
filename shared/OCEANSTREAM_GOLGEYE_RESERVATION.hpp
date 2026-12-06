/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_GOLGEYE_RESERVATION_HPP
#define SWE_OCEANSTREAM_GOLGEYE_RESERVATION_HPP
namespace OCEANSTREAM::GOLGEYE_RESERVATION {
using U64=unsigned long long;constexpr U64 MAX=~U64{0};
enum class PHASE:unsigned char{EMPTY,RESERVED,ACTIVE,RELEASED,CANCELLED};
enum class RESULT:unsigned char{HOLD,ACCEPTED,CONFLICT,CAPACITY_HOLD,LEDGER_FULL};
struct VECTOR{U64 chips{},jewels{},bus{};};
constexpr bool FITS(VECTOR a,VECTOR b) noexcept{return b.chips<=a.chips&&b.jewels<=a.jewels&&b.bus<=a.bus;}
constexpr VECTOR SUBTRACT(VECTOR a,VECTOR b) noexcept{return {a.chips-b.chips,a.jewels-b.jewels,a.bus-b.bus};}
struct REQUEST{U64 photon{},island{},workload{},protocol{},route_revision{},resource_receipt{},expected_generation{};VECTOR demand{};};
constexpr bool VALID(const REQUEST& r) noexcept{return r.photon&&r.island&&r.workload&&r.protocol&&r.route_revision&&r.resource_receipt&&r.expected_generation&&r.demand.bus&&(r.demand.chips||r.demand.jewels);}
struct ENTRY{REQUEST original{};PHASE phase{};U64 admission_receipt{},completion_receipt{},cancellation_receipt{};};
template<unsigned N>struct POOL{static_assert(N>0);VECTOR capacity{},available{};ENTRY ledger[N]{};unsigned used{};U64 generation{1},high_water_photon{};};
template<unsigned N>constexpr POOL<N> INITIAL(VECTOR c) noexcept{POOL<N> p{};p.capacity=p.available=c;return p;}
template<unsigned N>constexpr bool INTEGRITY(const POOL<N>& p) noexcept{
 if(!p.generation||p.used>N||!FITS(p.capacity,p.available))return false;
 auto remaining=p.capacity;U64 prior=0;
 for(unsigned i=0;i<p.used;++i){const auto& e=p.ledger[i];const auto& r=e.original;
 if(!VALID(r)||r.photon<=prior||r.expected_generation>=p.generation)return false;prior=r.photon;
 switch(e.phase){
 case PHASE::RESERVED:if(e.admission_receipt||e.completion_receipt||e.cancellation_receipt)return false;break;
 case PHASE::ACTIVE:if(!e.admission_receipt||e.completion_receipt||e.cancellation_receipt)return false;break;
 case PHASE::RELEASED:if(!e.admission_receipt||!e.completion_receipt||e.cancellation_receipt)return false;break;
 case PHASE::CANCELLED:if(!e.cancellation_receipt||e.admission_receipt||e.completion_receipt)return false;break;
 default:return false;}
 if(e.phase==PHASE::RESERVED||e.phase==PHASE::ACTIVE){if(!FITS(remaining,r.demand))return false;remaining=SUBTRACT(remaining,r.demand);
 for(unsigned j=0;j<i;++j){const auto& x=p.ledger[j];if((x.phase==PHASE::RESERVED||x.phase==PHASE::ACTIVE)&&x.original.island==r.island&&x.original.workload==r.workload)return false;}}
 }
 return prior==p.high_water_photon&&remaining.chips==p.available.chips&&remaining.jewels==p.available.jewels&&remaining.bus==p.available.bus;
}
template<unsigned N>constexpr RESULT RESERVE(POOL<N>& p,const REQUEST& r) noexcept{
 if(!INTEGRITY(p))return RESULT::CONFLICT;if(!VALID(r)||p.generation==MAX)return RESULT::HOLD;
 if(r.expected_generation!=p.generation||r.photon<=p.high_water_photon)return RESULT::CONFLICT;
 if(p.used==N)return RESULT::LEDGER_FULL;if(!FITS(p.available,r.demand))return RESULT::CAPACITY_HOLD;
 auto c=p;c.available=SUBTRACT(c.available,r.demand);c.ledger[c.used++]={r,PHASE::RESERVED,0,0,0};c.high_water_photon=r.photon;++c.generation;
 if(!INTEGRITY(c))return RESULT::CONFLICT;p=c;return RESULT::ACCEPTED;
}
struct EVIDENCE{U64 photon{},island{},workload{},protocol{},revision{},receipt{};PHASE next{};bool externally_verified{};};
// External verifier and serialized publisher required; handles alone are not authentication.
template<unsigned N>constexpr RESULT TRANSITION(POOL<N>& p,const EVIDENCE& w,U64 generation) noexcept{
 if(!INTEGRITY(p)||generation!=p.generation)return RESULT::CONFLICT;
 if(!w.externally_verified||!w.receipt||p.generation==MAX)return RESULT::HOLD;
 unsigned i=0;while(i<p.used&&p.ledger[i].original.photon!=w.photon)++i;if(i==p.used)return RESULT::CONFLICT;
 auto c=p;auto& e=c.ledger[i];const auto& r=e.original;
 if(w.island!=r.island||w.workload!=r.workload||w.protocol!=r.protocol||w.revision!=r.route_revision)return RESULT::CONFLICT;
 if(e.phase==PHASE::RESERVED&&w.next==PHASE::ACTIVE)e.admission_receipt=w.receipt;
 else if((e.phase==PHASE::ACTIVE&&w.next==PHASE::RELEASED)||(e.phase==PHASE::RESERVED&&w.next==PHASE::CANCELLED)){
 if(!FITS(SUBTRACT(c.capacity,c.available),r.demand))return RESULT::CONFLICT;
 c.available.chips+=r.demand.chips;c.available.jewels+=r.demand.jewels;c.available.bus+=r.demand.bus;
 if(w.next==PHASE::RELEASED)e.completion_receipt=w.receipt;else e.cancellation_receipt=w.receipt;
 }else return RESULT::CONFLICT;
 e.phase=w.next;++c.generation;if(!INTEGRITY(c))return RESULT::CONFLICT;p=c;return RESULT::ACCEPTED;
}
inline constexpr bool HARDWARE_ALLOCATION_IMPLEMENTED=false,RESERVATION_AUTHORIZES_EXECUTION=false;
}
#endif
