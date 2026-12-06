/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_OCEANSTREAM_DREAM_VALIDATION_HPP
#define SWE_OCEANSTREAM_DREAM_VALIDATION_HPP
#include "OCEANSTREAM_DREAM.hpp"
namespace OCEANSTREAM::DREAM_VALIDATION {
namespace D=DREAM;namespace P=STREAM_PHOTON;namespace R=GOLGEYE_RESERVATION;namespace J=STREAM_JSON;
struct DESTINATION{char bytes[64]{};unsigned used{},segments{};bool reject{};constexpr bool WRITE(const char* s,unsigned n) noexcept{if(reject||n>64-used)return false;for(unsigned i=0;i<n;++i)bytes[used++]=s[i];++segments;return true;}};
struct EMITTER{template<class W>constexpr void operator()(W& w)const noexcept{w.RAW("{\"n\":");w.NUMBER(256);w.RAW(",\"s\":");w.STRING("A\nB");w.PUT('}');}};
constexpr bool VERIFY(unsigned capacity,bool reject=false) noexcept{
 auto pool=R::INITIAL<2>({16,0,1});P::SIGNAL signal{};signal.identity=1;signal.island=1;signal.workload=1;signal.protocol=1;signal.revision=1;signal.source_receipt=1;signal.resource_receipt=1;signal.pool_generation=pool.generation;signal.bus_width=8;
 const auto count=D::COUNT(EMITTER{},signal);if(count.state!=D::STATE::COUNTED)return false;
 const auto s=P::PREPARE(count.signal,capacity,16);const auto r=P::REQUEST(s);if(!r.valid||R::RESERVE(pool,r.request)!=R::RESULT::ACCEPTED)return false;
 char storage[16]{};DESTINATION d{};d.reject=reject;
 if(D::WRITE(EMITTER{},count,s,pool,d,storage,capacity).state!=D::STATE::HOLD)return false;
 const R::EVIDENCE admit{1,1,1,1,1,2,R::PHASE::ACTIVE,true};if(R::TRANSITION(pool,admit,pool.generation)!=R::RESULT::ACCEPTED)return false;
 auto bad=s;bad.source_receipt=2;if(D::WRITE(EMITTER{},count,bad,pool,d,storage,capacity).state!=D::STATE::CONTRADICTION)return false;
 const auto w=D::WRITE(EMITTER{},count,s,pool,d,storage,capacity);
 if(reject)return w.state==D::STATE::IO_FAILURE&&d.used==0;
 constexpr char expected[]="{\"n\":256,\"s\":\"A\\nB\"}";constexpr unsigned n=sizeof(expected)-1;
 if(w.state!=D::STATE::PROVISIONAL||d.used!=n||d.segments!=(n+capacity-1)/capacity)return false;
 for(unsigned i=0;i<n;++i)if(d.bytes[i]!=expected[i])return false;return true;
}
constexpr bool UTF8() noexcept{J::COUNT_SINK sink{};J::WRITER<J::COUNT_SINK> w{sink};constexpr char invalid[]{static_cast<char>(0xc0),static_cast<char>(0x80)};w.STRING(invalid,2);return !w.valid&&sink.count.exact.limb[0]==0;}
static_assert(VERIFY(1));static_assert(VERIFY(2));static_assert(VERIFY(4));static_assert(VERIFY(8));static_assert(VERIFY(16));static_assert(VERIFY(1,true));static_assert(UTF8());
}
#endif
