/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_DREAM_PHOTON_HPP
#define SWE_OCEANSTREAM_DREAM_PHOTON_HPP
#include "OCEANSTREAM_DREAM_RESUMABLE.hpp"
namespace OCEANSTREAM::DREAM_PHOTON {
namespace D=DREAM_RESUMABLE;namespace P=STREAM_PHOTON;namespace R=GOLGEYE_RESERVATION;using U64=unsigned long long;
struct SIGNAL{D::SEGMENT segment{};bool valid{};};
template<unsigned N,unsigned M>constexpr SIGNAL PREVIEW(const D::SESSION<N>& s,const R::POOL<M>& pool,U64 identity,U64 receipt,U64 epoch,unsigned light,unsigned preferred,unsigned bus) noexcept{
 SIGNAL out{};if(!D::INTEGRITY(s)||s.state!=D::STATE::HOLD||!R::INTEGRITY(pool)||identity<=s.photon||identity<=pool.high_water_photon||receipt<=s.last_resource||epoch<=s.last_epoch||light>=256||s.ordinal==~U64{0}||!preferred||!pool.available.bus||!pool.available.chips)return out;
 auto remaining=CHIPS::SUBTRACT(s.total.exact,s.accepted.exact);if(remaining.state!=CHIPS::STATE::EXACT)return out;
 unsigned cap=preferred<N?preferred:N;if(pool.available.chips<cap)cap=static_cast<unsigned>(pool.available.chips);
 if(CHIPS::COMPARE(remaining.value,CHIPS::LIFT(cap))<0){cap=0;for(unsigned i=remaining.value.used;i;--i)cap=cap*256u+remaining.value.limb[i-1];}
 auto p=s.original;p.identity=identity;p.resource_receipt=receipt;p.pool_generation=pool.generation;p.bus_width=bus;p=P::PREPARE(p,cap,cap);
 out.segment={p,s.accepted,s.photon,s.ordinal+1,epoch,light};out.valid=p.state==P::STATE::PREVIEW;return out;
}
}
#endif
