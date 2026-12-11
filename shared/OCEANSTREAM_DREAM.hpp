/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_DREAM_HPP
#define SWE_OCEANSTREAM_DREAM_HPP
#include "OCEANSTREAM_STREAM_BUFFER.hpp"
#include "PENTAGONAL_BRIDGE.hpp"
#include "OCEANSTREAM_STREAM_PHOTON.hpp"
#include "GLONASS_OCTOBER11.hpp"
#include "GLONASS_V_DAY_D_DAY.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R02.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R03.hpp"
namespace OCEANSTREAM::DREAM {
namespace OCTOBER11_LADDERDI = ::GLONASS::OCTOBER11_LADDERDI;
namespace OCTOBER11 = ::GLONASS::OCTOBER11;
namespace V_DAY_D_DAY = ::GLONASS::V_DAY_D_DAY;
namespace J=STREAM_JSON;namespace B=STREAM_BUFFER;namespace P=STREAM_PHOTON;namespace C=STREAM_COUNTER;namespace R=GOLGEYE_RESERVATION;
enum class STATE:unsigned char{HOLD,COUNTED,PROVISIONAL,CONTRADICTION,IO_FAILURE};
struct WITNESS{STATE state{};P::SIGNAL signal{};C::COUNTER emitted{};};
// EMITTER must deterministically emit the same frozen source in both passes.
// Source custody and destination transactions are external contracts.
template<class EMITTER>constexpr WITNESS COUNT(const EMITTER& emit,P::SIGNAL signal) noexcept{
 WITNESS out{};signal.state=P::STATE::HOLD;signal.staging_bytes=0;J::COUNT_SINK sink{};J::WRITER<J::COUNT_SINK> w{sink};emit(w);signal.measured=sink.count;out.signal=signal;
 if(w.valid&&P::VALID(signal))out.state=STATE::COUNTED;return out;
}
template<class EMITTER,class DESTINATION,unsigned N>constexpr WITNESS WRITE(const EMITTER& emit,const WITNESS& counted,const P::SIGNAL& s,const R::POOL<N>& pool,DESTINATION& destination,char* storage,unsigned capacity) noexcept{
 WITNESS out{};out.signal=s;
 const auto& f=counted.signal;
 if(counted.state!=STATE::COUNTED||f.identity!=s.identity||f.island!=s.island||f.workload!=s.workload||f.protocol!=s.protocol||f.revision!=s.revision||f.source_receipt!=s.source_receipt||f.wing!=s.wing||!C::SAME(f.measured,s.measured)) {out.state=STATE::CONTRADICTION;return out;}
 const auto proposal=P::REQUEST(s);if(!proposal.valid||!storage||capacity!=s.staging_bytes||!R::INTEGRITY(pool))return out;
 bool active=false;for(unsigned i=0;i<pool.used;++i){const auto& e=pool.ledger[i];const auto& r=e.original;const auto& q=proposal.request;if(r.photon==q.photon&&r.island==q.island&&r.workload==q.workload&&r.protocol==q.protocol&&r.route_revision==q.route_revision&&r.resource_receipt==q.resource_receipt&&r.expected_generation==q.expected_generation&&r.demand.chips==q.demand.chips&&r.demand.jewels==q.demand.jewels&&r.demand.bus==q.demand.bus&&e.phase==R::PHASE::ACTIVE&&e.admission_receipt)active=true;}
 if(!active)return out;
 B::BUFFER<DESTINATION> buffer{destination,storage,capacity};J::WRITER<decltype(buffer)> w{buffer};emit(w);
 if(!w.valid||!buffer.FINISH()){out.emitted=buffer.emitted;out.state=STATE::IO_FAILURE;return out;}
 out.emitted=buffer.emitted;out.state=C::SAME(s.measured,out.emitted)?STATE::PROVISIONAL:STATE::CONTRADICTION;return out;
}
namespace LINKING_STREAM {
namespace L=::GLONASS::OCTOBER11_LADDERDI_R03;
struct COUNTED { WITNESS stream{}; L::TRACE ladder{}; };
template<class E> constexpr COUNTED COUNT(const E& emit,P::SIGNAL signal,const L::ROUTE& route) noexcept {
 COUNTED c{};if(route.subject!=signal.identity||route.revision!=signal.revision||L::execute(route,c.ladder)!=L::STATUS::EXACT)return c;
 c.stream=DREAM::COUNT(emit,signal);return c;
}
template<class E,class D,unsigned N> constexpr WITNESS WRITE(const E& emit,const COUNTED& c,const P::SIGNAL& s,const R::POOL<N>& pool,D& dest,char* storage,unsigned capacity,const L::ROUTE& route) noexcept {
 unsigned word=0;if(route.subject!=s.identity||route.revision!=s.revision||L::recover(c.ladder,route,word)!=L::STATUS::EXACT)return {};
 return DREAM::WRITE(emit,c.stream,s,pool,dest,storage,capacity);
}
}

namespace BRIDGED_STREAM {
namespace B=::GLONASS::PENTAGONAL_BRIDGE;
struct COUNTED {WITNESS stream{};B::RECEIPT bridge{};};
template<class E> constexpr COUNTED COUNT(const E& emit,P::SIGNAL signal,const B::ROUTE& route) noexcept {
 COUNTED c{};if(route.domain!=B::DOMAIN_KIND::DREAM||route.subject!=signal.identity||route.revision!=signal.revision||B::build(route,c.bridge)!=B::STATUS::EXACT)return {};
 c.stream=DREAM::COUNT(emit,signal);return c.stream.state==STATE::COUNTED?c:COUNTED{};
}
template<class E,class D,unsigned N> constexpr WITNESS WRITE(const E& emit,const COUNTED& c,const P::SIGNAL& s,const R::POOL<N>& pool,D& dest,char* storage,unsigned capacity,const B::ROUTE& route) noexcept {
 if(B::verify(c.bridge,route,B::DOMAIN_KIND::DREAM,s.identity,s.revision)!=B::STATUS::EXACT)return {};
 return DREAM::WRITE(emit,c.stream,s,pool,dest,storage,capacity);
}
}

// PROVISIONAL is byte-count agreement only, never digest/schema/publication PASS.
inline constexpr bool PUBLICATION_AUTHORIZED=false;
}
#endif
