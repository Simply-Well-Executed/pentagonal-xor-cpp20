/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_DREAM_BYLIGHT_VALIDATION_HPP
#define SWE_OCEANSTREAM_DREAM_BYLIGHT_VALIDATION_HPP
#include "OCEANSTREAM_DREAM_PHOTON.hpp"
#include "OCEANSTREAM_CHROMATIX_TORIX_VALIDATION.hpp"
namespace OCEANSTREAM::DREAM_BYLIGHT_VALIDATION {
namespace D=DREAM_RESUMABLE;namespace P=DREAM_PHOTON;namespace R=GOLGEYE_RESERVATION;namespace L=BYLIGHT;namespace C=STREAM_COUNTER;
struct DESTINATION{
 unsigned char bytes[256]{};unsigned used{},limit{3},calls{};bool fail{},excess{};
 constexpr D::RESPONSE WRITE(const unsigned char* src,unsigned n,const D::SEGMENT& seg,const C::COUNTER& offset) noexcept{
 ++calls;if(excess)return {D::IO::ACCEPTED,n+1};if(CHIPS::COMPARE(offset.exact,CHIPS::LIFT(used))!=0)return {D::IO::FAILED,0};
 unsigned k=n<limit?n:limit;if(k>256-used)return {D::IO::FAILED,0};
 for(unsigned i=0;i<k;++i)bytes[used++]=static_cast<unsigned char>(L::RX_WORD(src[i],seg.light));
 return {fail?D::IO::FAILED:k<n?D::IO::WOULD_BLOCK:D::IO::ACCEPTED,k};
 }
};
constexpr DREAM::WITNESS SOURCE(unsigned size) noexcept{
 DREAM::WITNESS w{};w.state=DREAM::STATE::COUNTED;auto& s=w.signal;s.identity=s.island=s.workload=s.protocol=s.revision=s.source_receipt=s.resource_receipt=s.pool_generation=1;s.bus_width=8;s.measured.ADD(size);return w;
}
template<unsigned N,unsigned M>constexpr bool OPEN(D::SESSION<N>& s,R::POOL<M>& pool,const unsigned char* bytes,unsigned n,unsigned light,unsigned bus=8) noexcept{
 auto p=P::PREVIEW(s,pool,s.photon+1,s.last_resource+1,s.last_epoch+1,light,n,bus);if(!p.valid)return false;
 const auto& q=p.segment.reservation;auto r=STREAM_PHOTON::REQUEST(q);if(!r.valid||R::RESERVE(pool,r.request)!=R::RESULT::ACCEPTED)return false;
 const R::EVIDENCE e{q.identity,q.island,q.workload,q.protocol,q.revision,1,R::PHASE::ACTIVE,true};
 if(R::TRANSITION(pool,e,pool.generation)!=R::RESULT::ACCEPTED)return false;
 return D::STAGE(s,p.segment,pool,bytes,n)==D::STATE::ACTIVE;
}
template<unsigned N,unsigned M>constexpr bool CLOSE(D::SESSION<N>& s,R::POOL<M>& pool) noexcept{
 const auto& q=s.current.reservation;const R::EVIDENCE e{q.identity,q.island,q.workload,q.protocol,q.revision,2,R::PHASE::RELEASED,true};
 if(s.state!=D::STATE::TAIL||D::TAIL(s,pool,2)!=D::STATE::HOLD||R::TRANSITION(pool,e,pool.generation)!=R::RESULT::ACCEPTED)return false;
 const auto r=D::TAIL(s,pool,2);return r==D::STATE::HOLD||r==D::STATE::COMPLETE;
}
constexpr bool DYNAMIC() noexcept{
 auto s=D::START<16>(SOURCE(256));auto pool=R::INITIAL<64>({16,0,1});DESTINATION d{};unsigned char source[256]{};for(unsigned i=0;i<256;++i)source[i]=static_cast<unsigned char>(i);
 unsigned offset=0;unsigned long long receipt=0;
 while(offset<256){unsigned n=5+(offset%12);if(n>256-offset)n=256-offset;
 if(!OPEN(s,pool,source+offset,n,(offset*37+65)%256,1u<<(offset%4)))return false;
 const auto frozen=s.current;const auto before=d.used;
 D::CREDIT zero{s.photon,s.last_epoch,++receipt,0,8,true};
 if(D::TRANSMIT(s,pool,zero,d)!=D::STATE::BACKPRESSURE||d.used!=before)return false;
 if(D::TRANSMIT(s,pool,zero,d)!=D::STATE::CONTRADICTION||d.used!=before)return false;
 auto stale=zero;stale.receipt=receipt+1;stale.epoch=0;if(D::TRANSMIT(s,pool,stale,d)!=D::STATE::CONTRADICTION)return false;
 while(s.cursor<s.used){D::CREDIT c{s.photon,s.last_epoch,++receipt,5,4,true};const auto state=D::TRANSMIT(s,pool,c,d);if(state!=D::STATE::ACTIVE&&state!=D::STATE::BACKPRESSURE&&state!=D::STATE::TAIL)return false;
 if(s.current.light!=frozen.light||s.current.epoch!=frozen.epoch||!D::INTEGRITY(s))return false;}
 if(!CLOSE(s,pool))return false;offset+=n;
 }
 if(s.state!=D::STATE::COMPLETE||d.used!=256||s.accepted.WIDTH()!=2||pool.available.chips!=16||pool.available.bus!=1)return false;
 for(unsigned i=0;i<256;++i)if(d.bytes[i]!=source[i])return false;return true;
}
constexpr bool NEUTRALITY() noexcept{
 for(unsigned v=0;v<256;++v){auto s=D::START<1>(SOURCE(1));auto p=R::INITIAL<1>({1,0,1});DESTINATION d{};const unsigned char byte=static_cast<unsigned char>(v);
 if(!OPEN(s,p,&byte,1,65)||D::TRANSMIT(s,p,{1,1,1,1,1,true},d)!=D::STATE::TAIL||d.used!=1||d.bytes[0]!=byte||d.calls!=1)return false;}
 return true;
}
constexpr bool FAILURE(bool excess) noexcept{
 auto s=D::START<4>(SOURCE(4));auto p=R::INITIAL<1>({4,0,1});DESTINATION d{};unsigned char b[4]{1,2,3,4};if(!OPEN(s,p,b,4,65))return false;
 d.fail=!excess;d.excess=excess;
 const auto r=D::TRANSMIT(s,p,{1,1,1,4,4,true},d);return excess?r==D::STATE::CONTRADICTION&&s.cursor==0:r==D::STATE::IO_FAILURE&&s.cursor==3&&d.used==3;
}
// Full source/light Cartesian product executed by standalone native probe.
constexpr bool PAIRS(unsigned begin,unsigned end) noexcept{
 for(unsigned v=begin;v<end;++v)for(unsigned m=0;m<256;++m){auto w=L::OBSERVE({1,1,1,1,v,v,m});if(w.state!=L::STATE::REVIEWABLE||L::RX_WORD(w.tx.vista,m)!=v||L::N::MPEG_LAB::RX(w.tx,2)!=256)return false;}return true;
}
static_assert(PAIRS(0,1));static_assert(FAILURE(false));static_assert(FAILURE(true));
// Runtime probe exercises full dynamic and neutrality families to bound constexpr cost.
}
#endif
