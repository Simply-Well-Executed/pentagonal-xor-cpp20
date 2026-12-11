/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_DREAM_RESUMABLE_HPP
#define SWE_OCEANSTREAM_DREAM_RESUMABLE_HPP
#include "OCEANSTREAM_DREAM.hpp"
#include "PENTAGONAL_BRIDGE.hpp"
#include "OCEANSTREAM_BYLIGHT.hpp"
#include "GLONASS_OCTOBER11.hpp"
#include "GLONASS_V_DAY_D_DAY.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R02.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R03.hpp"
namespace OCEANSTREAM::DREAM_RESUMABLE {
namespace OCTOBER11_LADDERDI = ::GLONASS::OCTOBER11_LADDERDI;
namespace OCTOBER11 = ::GLONASS::OCTOBER11;
namespace V_DAY_D_DAY = ::GLONASS::V_DAY_D_DAY;
namespace C=STREAM_COUNTER;namespace P=STREAM_PHOTON;namespace R=GOLGEYE_RESERVATION;namespace T=CHROMATIX_TORIX;namespace L=BYLIGHT;
using U64=unsigned long long;
enum class STATE:unsigned char{HOLD,ACTIVE,BACKPRESSURE,TAIL,COMPLETE,CONTRADICTION,IO_FAILURE};
enum class IO:unsigned char{ACCEPTED,WOULD_BLOCK,FAILED};
struct RESPONSE{IO state{IO::WOULD_BLOCK};unsigned accepted{};};
struct SEGMENT{P::SIGNAL reservation{};C::COUNTER offset{};U64 predecessor{},ordinal{},epoch{};unsigned light{};};
struct CREDIT{U64 photon{},epoch{},receipt{};unsigned bytes{},quantum{};bool externally_verified{};};
template<unsigned N>struct SESSION{
 static_assert(N>0);P::SIGNAL original{};C::COUNTER total{},produced{},accepted{};unsigned char staging[N]{};
 SEGMENT current{};unsigned used{},cursor{};U64 photon{},ordinal{},last_epoch{},last_credit{},last_resource{};STATE state{};bool initialized{};
};
template<unsigned N>constexpr bool INTEGRITY(const SESSION<N>& s) noexcept{
 if(!s.initialized||!P::VALID(s.original)||!C::SAME(s.total,s.original.measured)||!s.produced.WIDTH()||!s.accepted.WIDTH()||s.cursor>s.used||s.used>N)return false;
 auto q=s.accepted;if(!q.ADD(s.used-s.cursor)||!C::SAME(q,s.produced)||CHIPS::COMPARE(s.produced.exact,s.total.exact)>0)return false;
 if(s.state==STATE::HOLD||s.state==STATE::COMPLETE)return !s.used&&!s.cursor&&(s.state!=STATE::COMPLETE||C::SAME(s.accepted,s.total));
 if(s.state==STATE::ACTIVE||s.state==STATE::BACKPRESSURE||s.state==STATE::TAIL){auto end=s.current.offset;auto pos=s.current.offset;return s.used&&s.photon==s.current.reservation.identity&&s.ordinal==s.current.ordinal&&s.last_epoch==s.current.epoch&&s.last_resource==s.current.reservation.resource_receipt&&end.ADD(s.used)&&pos.ADD(s.cursor)&&C::SAME(end,s.produced)&&C::SAME(pos,s.accepted)&&(s.state==STATE::TAIL?s.cursor==s.used:s.cursor<s.used);}
 return true;
}
template<unsigned N>constexpr SESSION<N> START(const DREAM::WITNESS& counted) noexcept{
 SESSION<N> s{};if(counted.state!=DREAM::STATE::COUNTED||!P::VALID(counted.signal))return s;
 s.original=counted.signal;s.total=counted.signal.measured;s.initialized=true;if(C::SAME(s.total,s.accepted))s.state=STATE::COMPLETE;return s;
}
constexpr bool SAME_SOURCE(const P::SIGNAL& a,const P::SIGNAL& b) noexcept{return a.island==b.island&&a.workload==b.workload&&a.protocol==b.protocol&&a.revision==b.revision&&a.source_receipt==b.source_receipt&&a.wing==b.wing&&C::SAME(a.measured,b.measured);}
template<unsigned M>constexpr const R::ENTRY* ENTRY(const R::POOL<M>& pool,const SEGMENT& seg,R::PHASE phase) noexcept{
 if(!R::INTEGRITY(pool))return nullptr;const auto proposal=P::REQUEST(seg.reservation);if(!proposal.valid)return nullptr;const auto& q=proposal.request;
 for(unsigned i=0;i<pool.used;++i){const auto& e=pool.ledger[i];const auto& r=e.original;if(r.photon==q.photon&&r.island==q.island&&r.workload==q.workload&&r.protocol==q.protocol&&r.route_revision==q.route_revision&&r.resource_receipt==q.resource_receipt&&r.expected_generation==q.expected_generation&&r.demand.chips==q.demand.chips&&r.demand.jewels==q.demand.jewels&&r.demand.bus==q.demand.bus&&e.phase==phase&&e.admission_receipt)return &e;}return nullptr;
}
template<unsigned N,unsigned M>constexpr STATE STAGE(SESSION<N>& s,const SEGMENT& seg,const R::POOL<M>& pool,const unsigned char* bytes,unsigned size) noexcept{
 if(!INTEGRITY(s)){s.state=STATE::CONTRADICTION;return s.state;}
 if(s.state!=STATE::HOLD)return STATE::HOLD;
 const auto& p=seg.reservation;
 if(!SAME_SOURCE(s.original,p)||!C::SAME(seg.offset,s.accepted)||seg.predecessor!=s.photon||s.ordinal==~U64{0}||seg.ordinal!=s.ordinal+1||p.identity<=s.photon||seg.epoch<=s.last_epoch||p.resource_receipt<=s.last_resource||seg.light>=256)return STATE::CONTRADICTION;
 if(!bytes||!size||size>N||size!=p.staging_bytes||!ENTRY(pool,seg,R::PHASE::ACTIVE))return STATE::HOLD;
 auto next=s.produced;if(!next.ADD(size)||CHIPS::COMPARE(next.exact,s.total.exact)>0)return STATE::CONTRADICTION;
 for(unsigned i=0;i<size;++i)s.staging[i]=static_cast<unsigned char>(L::N::MPEG_LAB::TX(bytes[i],seg.light,seg.epoch).vista);
 s.current=seg;s.used=size;s.cursor=0;s.produced=next;s.photon=p.identity;s.ordinal=seg.ordinal;s.last_epoch=seg.epoch;s.last_resource=p.resource_receipt;s.state=STATE::ACTIVE;return s.state;
}
// Caller owns serialized destination transaction. WRITE receives encoded bytes
// and frozen segment metadata; exact accepted prefix is reported synchronously.
template<unsigned N,unsigned M,class DESTINATION>constexpr STATE TRANSMIT(SESSION<N>& s,const R::POOL<M>& pool,const CREDIT& c,DESTINATION& d) noexcept{
 if(s.state!=STATE::ACTIVE&&s.state!=STATE::BACKPRESSURE)return s.state;
 if(!INTEGRITY(s)){s.state=STATE::CONTRADICTION;return s.state;}
 if(!ENTRY(pool,s.current,R::PHASE::ACTIVE)||!c.externally_verified||!c.receipt)return STATE::HOLD;
 if(c.photon!=s.photon||c.epoch!=s.last_epoch||c.receipt<=s.last_credit)return STATE::CONTRADICTION;
 const unsigned pending=s.used-s.cursor;
 const auto prism=T::TORIX({s.photon,s.original.source_receipt,s.original.revision,s.photon,c.receipt,pending,s.current.reservation.staging_bytes,c.bytes,c.quantum,0,true});
 s.last_credit=c.receipt; // single-use grant; unused credit is not automatically replenished
 if(!prism.offered){s.state=STATE::BACKPRESSURE;return s.state;}
 const RESPONSE r=d.WRITE(s.staging+s.cursor,prism.offered,s.current,s.accepted);
 if(r.accepted>prism.offered||(r.state!=IO::ACCEPTED&&r.state!=IO::WOULD_BLOCK&&r.state!=IO::FAILED)){s.state=STATE::CONTRADICTION;return s.state;}
 const auto witness=T::RECONCILE(prism,r.accepted);
 if(witness.state==T::STATE::CONFLICT||!s.accepted.ADD(r.accepted)){s.state=STATE::CONTRADICTION;return s.state;}
 s.cursor+=r.accepted;
 if(r.state==IO::FAILED)s.state=STATE::IO_FAILURE;
 else if(s.cursor==s.used)s.state=STATE::TAIL;
 else if(r.state==IO::WOULD_BLOCK||!r.accepted)s.state=STATE::BACKPRESSURE;
 else s.state=STATE::ACTIVE;
 if(!INTEGRITY(s))s.state=STATE::CONTRADICTION;return s.state;
}
template<unsigned N,unsigned M>constexpr STATE TAIL(SESSION<N>& s,const R::POOL<M>& pool,U64 completion) noexcept{
 if(s.state!=STATE::TAIL)return STATE::HOLD;
 if(!INTEGRITY(s)){s.state=STATE::CONTRADICTION;return s.state;}
 const auto* e=ENTRY(pool,s.current,R::PHASE::RELEASED);if(!e||!completion||e->completion_receipt!=completion)return STATE::HOLD;
 s.used=s.cursor=0;s.state=C::SAME(s.accepted,s.total)?STATE::COMPLETE:STATE::HOLD;return s.state;
}
namespace LINKING_STREAM {
namespace Q=::GLONASS::OCTOBER11_LADDERDI_R03;
template<unsigned N> struct SESSION { DREAM_RESUMABLE::SESSION<N> stream{};Q::TRACE ladder{}; };
template<unsigned N> constexpr SESSION<N> START(const DREAM::LINKING_STREAM::COUNTED& c,const Q::ROUTE& route) noexcept {
 SESSION<N> s{};unsigned word=0;
 if(route.subject!=c.stream.signal.identity||route.revision!=c.stream.signal.revision||Q::recover(c.ladder,route,word)!=Q::STATUS::EXACT)return s;
 s.stream=DREAM_RESUMABLE::START<N>(c.stream);s.ladder=c.ladder;return s;
}
template<unsigned N> constexpr bool admitted(const SESSION<N>& s,const Q::ROUTE& route) noexcept {
 unsigned word=0;return s.stream.initialized&&route.subject==s.stream.original.identity&&route.revision==s.stream.original.revision&&Q::recover(s.ladder,route,word)==Q::STATUS::EXACT;
}
template<unsigned N,unsigned M> constexpr STATE STAGE(SESSION<N>& s,const SEGMENT& seg,const R::POOL<M>& pool,const unsigned char* bytes,unsigned size,const Q::ROUTE& route) noexcept {
 if(!admitted(s,route))return STATE::HOLD;return DREAM_RESUMABLE::STAGE(s.stream,seg,pool,bytes,size);
}
template<unsigned N,unsigned M,class D> constexpr STATE TRANSMIT(SESSION<N>& s,const R::POOL<M>& pool,const CREDIT& c,D& d,const Q::ROUTE& route) noexcept {
 if(!admitted(s,route))return STATE::HOLD;return DREAM_RESUMABLE::TRANSMIT(s.stream,pool,c,d);
}
template<unsigned N,unsigned M> constexpr STATE TAIL(SESSION<N>& s,const R::POOL<M>& pool,U64 completion,const Q::ROUTE& route) noexcept {
 if(!admitted(s,route))return STATE::HOLD;return DREAM_RESUMABLE::TAIL(s.stream,pool,completion);
}
}

namespace BRIDGED_STREAM {
namespace B=::GLONASS::PENTAGONAL_BRIDGE;
template<unsigned N> struct SESSION {DREAM_RESUMABLE::SESSION<N> stream{};B::RECEIPT bridge{};};
template<unsigned N> constexpr SESSION<N> START(const DREAM::BRIDGED_STREAM::COUNTED& c,const B::ROUTE& route) noexcept {
 SESSION<N> s{};if(B::verify(c.bridge,route,B::DOMAIN_KIND::DREAM,c.stream.signal.identity,c.stream.signal.revision)!=B::STATUS::EXACT)return s;
 s.stream=DREAM_RESUMABLE::START<N>(c.stream);s.bridge=c.bridge;return s;
}
template<unsigned N> constexpr bool admitted(const SESSION<N>& s,const B::ROUTE& route) noexcept {
 return s.stream.initialized&&B::verify(s.bridge,route,B::DOMAIN_KIND::DREAM,s.stream.original.identity,s.stream.original.revision)==B::STATUS::EXACT;
}
template<unsigned N,unsigned M> constexpr STATE STAGE(SESSION<N>& s,const SEGMENT& seg,const R::POOL<M>& pool,const unsigned char* bytes,unsigned size,const B::ROUTE& route) noexcept {
 if(!admitted(s,route))return STATE::HOLD;return DREAM_RESUMABLE::STAGE(s.stream,seg,pool,bytes,size);
}
template<unsigned N,unsigned M,class D> constexpr STATE TRANSMIT(SESSION<N>& s,const R::POOL<M>& pool,const CREDIT& c,D& d,const B::ROUTE& route) noexcept {
 if(!admitted(s,route))return STATE::HOLD;return DREAM_RESUMABLE::TRANSMIT(s.stream,pool,c,d);
}
template<unsigned N,unsigned M> constexpr STATE TAIL(SESSION<N>& s,const R::POOL<M>& pool,U64 completion,const B::ROUTE& route) noexcept {
 if(!admitted(s,route))return STATE::HOLD;return DREAM_RESUMABLE::TAIL(s.stream,pool,completion);
}
}

inline constexpr bool PUBLICATION_AUTHORIZED=false;
}
#endif
