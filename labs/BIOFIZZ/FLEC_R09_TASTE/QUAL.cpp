/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R09_TASTE.hpp"
namespace T=GLONASS::BIOFIZZ::FLEC_R09::TASTE;
namespace S=T::S;
using T::L;using T::U;
int main(){
 const S::PROFILE p{};
 unsigned samples=0,blocks=0,mutations=0;
 for(L x=-32768;x<=32767;++x){
  T::WITNESS w{};
  if(!T::compare_sample(p,S::ALL,x,w)||w.reconstructed!=x||!T::same(w.direct,w.restored)||
     w.base+w.residual!=x)return 1;
  ++samples;
 }
 for(unsigned k=0;k<3;++k){
  const auto style=static_cast<T::STYLE>(k);
  constexpr unsigned delays[]={1090,999,4092};
  for(unsigned mask=0;mask<16;++mask){
   T::SOURCE source{{1,2,3,4,5},48000,T::RATE,{}};
   for(unsigned j=0;j<4;++j)source.samples.x[j]=(mask&(1u<<j))?32767:-32768;
   T::BLOCK b{};T::REVIEW w{};
   if(!T::render(p,S::ALL,style,source,b)||!T::compare(source,style,b,w)||
      !w.aligned_identical||w.same_absolute_clock||
      b.cell[0].scheduled!=48000+delays[k]||b.cell[3].scheduled!=48003+delays[k])return 2;
   ++blocks;
  }
  const T::SOURCE independent{{1,2,3,4,5},48000,T::RATE,{{19616,-19616,0,1}}};
  T::BLOCK b{};
  if(!T::render(p,S::ALL,style,independent,b))return 3;
  for(unsigned j=0;j<4;++j){
   auto altered=b;T::REVIEW w{};
   altered.cell[j].bytes.byte[0]^=1;
   if(!T::compare(independent,style,altered,w)||w.aligned_identical||w.byte_mismatch!=(1u<<j)||w.original_mismatch||w.schedule_mismatch)return 4;
   ++mutations;
   altered=b;altered.cell[j].scheduled++;
   if(!T::compare(independent,style,altered,w)||w.aligned_identical||w.schedule_mismatch!=(1u<<j)||w.byte_mismatch||w.original_mismatch)return 5;
   ++mutations;
   altered=b;altered.cell[j].original++;
   if(!T::compare(independent,style,altered,w)||w.aligned_identical||w.original_mismatch!=(1u<<j)||w.byte_mismatch||w.schedule_mismatch)return 6;
   ++mutations;
  }
  T::REVIEW w{};auto wrong=b;wrong.key.source++;
  if(T::compare(independent,style,wrong,w))return 7;
  auto overflow=independent;overflow.first=~U(0)-3;
  if(T::render(p,S::ALL,style,overflow,b)||T::render(p,15,style,independent,b))return 8;
 }
 return samples==65536&&blocks==48&&mutations==36&&T::fixture()&&T::RELEASE_HOLD?0:9;
}
