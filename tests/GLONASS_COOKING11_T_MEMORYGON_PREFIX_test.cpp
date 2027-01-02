/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_COOKING11_T_MEMORYGON_PREFIX.hpp"
namespace P=GLONASS::COOKING11::T::REEL_TIME::RECOVERY::PREFIX;
namespace V=P::V;namespace T=P::T;namespace C=P::C;namespace J=P::J;
bool FIXTURES() noexcept {
 constexpr C::CONTEXT c{{23,1,7,9},81,17};
 constexpr T::G::CLOCK origin{2,80,true};
 J::RECORD source{};source.custody={23,1,7};
 const T::ESSENCE e(source);
 V::ITEM expected[3]{};
 expected[0].expected={1001,0,17,0,V::R::OP::BEGIN,0,0};
 expected[1].expected={1002,1001,17,0,V::R::OP::STEP,0,1};
 expected[2].expected={1003,1002,17,0,V::R::OP::STEP,1,2};
 J::U8 bytes[3*P::FRAME]{};
 for(unsigned i=0;i<3;++i){
  for(auto& w:expected[i].evidence.lane)w=J::WITNESS::VERIFIED;
  const auto p=C::PACK(c,expected[i].expected);
  if(p.status!=J::STATUS::PASS)return false;
  for(unsigned k=0;k<P::FRAME;++k)bytes[i*P::FRAME+k]=p.wire.bytes[k];
 }
 // All possible byte cut positions, including empty and exact boundaries.
 for(unsigned n=0;n<=sizeof(bytes);++n){
  const auto r=P::SCAN(bytes,n,expected,3,c,e,origin,1000);
  if(r.verified!=n/195||r.verified_lsn!=1000+n/195||r.tail_bytes!=n%195||
     r.tail!=(n%195?P::TAIL::PARTIAL_MATCH:P::TAIL::NONE)||
     r.status!=(n==sizeof(bytes)?P::STATUS::VERIFIED:P::STATUS::HOLD))return false;
 }
 // Every byte of a complete final frame: all eight single-bit mutations.
 for(unsigned k=0;k<195;++k)for(unsigned bit=0;bit<8;++bit){
  bytes[390+k]^=static_cast<J::U8>(1u<<bit);
  auto r=P::SCAN(bytes,585,expected,3,c,e,origin,1000);
  if(r.status!=P::STATUS::REJECTED||r.verified!=2)return false;
  bytes[390+k]^=static_cast<J::U8>(1u<<bit);
 }
 // Every possible nonempty torn-tail length, with a changed last byte.
 for(unsigned n=1;n<195;++n){
  bytes[390+n-1]^=1;
  auto r=P::SCAN(bytes,390+n,expected,3,c,e,origin,1000);
  if(r.status!=P::STATUS::REJECTED||r.tail!=P::TAIL::PARTIAL_CONFLICT||r.verified!=2)return false;
  bytes[390+n-1]^=1;
 }
 T::STATE out{};
 if(P::RECONSTRUCT(out,bytes,391,expected,3,c,e,origin,1000)!=P::STATUS::HOLD||out.seam!=1)return false;
 if(P::RECONSTRUCT(out,bytes,585,expected,3,c,e,origin,1000)!=P::STATUS::VERIFIED||out.seam!=2)return false;
 expected[1].evidence.lane[0]=J::WITNESS::MISSING;
 auto r=P::SCAN(bytes,585,expected,3,c,e,origin,1000);
 if(r.status!=P::STATUS::HOLD||r.verified!=1)return false;
 bytes[584]^=1;
 if(P::RECONSTRUCT(out,bytes,585,expected,3,c,e,origin,1000)!=P::STATUS::REJECTED||out.seam!=2)return false;
 bytes[584]^=1;
 return P::SCAN(bytes,586,expected,3,c,e,origin,1000).status==P::STATUS::REJECTED&&
 P::SCAN(bytes,391,expected,2,c,e,origin,1000).tail==P::TAIL::UNEXPECTED;
}
int main(){return FIXTURES()?0:1;}
