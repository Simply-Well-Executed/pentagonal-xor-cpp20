// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERLINE_BLOCKCHAIN_WIRE.hpp"
namespace GLONASS::SILVERLINE::BLOCKCHAIN::COMPARTMENTS {
namespace P=C::PAGEFILE;
struct ROW {
 P::RECORD expected{};
 P::OBSERVED intent{},commit{};
 const P::BLOCK* block{};
};
struct REPORT {U verified{},payload{},reserved{};C::H::Digest commitment{};};
// Canonical book-major order. Independent expected journal coordinates
// supplied by caller; actual observed bytes must match the hierarchy.
template<unsigned N,unsigned K> constexpr C::STATUS inspect(
 const C::MP::OBJECT<N>& magazine,
 const C::MP::BP::OBJECT<K> (&books)[N+1],
 const C::H::Digest* magazine_seal,
 const ROW* rows,U count,const C::H::Digest* independent,
 REPORT& out) noexcept {
 constexpr U total=(U(N)+1)*(U(K)+1);
 static_assert(total<=P::NATIVE::BATCH_LIMIT);
 if(count!=total||!rows)return C::STATUS::CONTRADICTED;
 const auto state=C::MP::verify(magazine,magazine_seal);
 if(state==::GLONASS::BOOK::STATUS::CONTRADICTED)return C::STATUS::CONTRADICTED;
 if(state!=::GLONASS::BOOK::STATUS::READY)return C::STATUS::HOLD;
 C::H::Stream h;REPORT r{};
 if(!D::word(h,0x534c434f4d500001ULL)||!h.update(magazine_seal->bytes,32)||
 !D::word(h,total))return C::STATUS::CONTRADICTED;
 for(unsigned j=0;j<=N;++j){
  const auto s=C::MP::resolve(magazine,j,books[j],magazine_seal);
  if(s==::GLONASS::BOOK::STATUS::HOLD)return C::STATUS::HOLD;
  if(s!=::GLONASS::BOOK::STATUS::READY)return C::STATUS::CONTRADICTED;
  for(unsigned k=0;k<=K;++k){
   const U i=U(j)*(U(K)+1)+k;const auto& row=rows[i];
   const auto& e=row.expected;const auto& c=books[j].compartments[k];
   if(!P::valid_record(e)||e.kind!=P::KIND::INTENT||e.sequence!=i+1||
   !C::T::same(e.page.key,c.key)||e.page.extent!=c.extent||
   !C::H::equal(e.page.seal,c.payload))return C::STATUS::CONTRADICTED;
   for(U p=0;p<i;++p)if(rows[p].expected.page.offset==e.page.offset||
    C::T::same(rows[p].expected.page.key,e.page.key))return C::STATUS::CONTRADICTED;
   C::F::FRAME f{};f.size=e.page.extent;
   if(row.block)for(U q=0;q<f.size;++q)f.bytes[q]=row.block->bytes[q];
   const auto recovery=P::recover(e,row.intent,row.commit,row.block?&f:nullptr);
   if(recovery==P::RECOVERY::CONTRADICTED)return C::STATUS::CONTRADICTED;
   if(recovery!=P::RECOVERY::CONTENT_VERIFIED)return C::STATUS::HOLD;
   P::BLOCK canonical{};
   if(!P::build_block(e,f,canonical)||!P::equal_block(canonical,*row.block))
    return C::STATUS::CONTRADICTED;
   C::F::VALUE value{};
   if(C::unpage(magazine,j,books[j],k,e.page,f,magazine_seal,value)!=C::STATUS::READY)
    return C::STATUS::CONTRADICTED;
   P::WIRE wire{};if(!P::encode(e,wire)||!h.update(wire.bytes,P::SIZE))
    return C::STATUS::CONTRADICTED;
   if(c.extent>~U(0)-r.payload)return C::STATUS::CONTRADICTED;
   r.payload+=c.extent;++r.verified;
  }
 }
 r.reserved=total*P::W::PAGE_BYTES;
 if(r.payload!=magazine.bytes||!h.finish(r.commitment))return C::STATUS::CONTRADICTED;
 if(!independent)return C::STATUS::HOLD;
 if(!C::H::equal(*independent,r.commitment))return C::STATUS::CONTRADICTED;
 out=r;return C::STATUS::READY;
}
inline constexpr bool RELEASE_HOLD=true;
}
