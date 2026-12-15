// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_RECOVERY.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE {
// One bit per fixed page, 128 KiB total. Caller owns exclusive access.
// No implicit release or reuse of a committed allocation.
inline constexpr U BITMAP_WORDS=W::PAGE_COUNT/64;
struct ALLOCATOR {
 U occupied[BITMAP_WORDS]{};
 U count{};
 constexpr bool reserve(U offset) noexcept {
  if(!W::within(offset,W::PAGE_BYTES)||count>=W::PAGE_COUNT)return false;
  const U page=offset/W::PAGE_BYTES,word=page/64,bit=U(1)<<(page%64);
  if(occupied[word]&bit)return false;
  occupied[word]|=bit;++count;return true;
 }
 constexpr bool contains(U offset) const noexcept {
  if(!W::within(offset,W::PAGE_BYTES))return false;
  const U page=offset/W::PAGE_BYTES;
  return (occupied[page/64]&(U(1)<<(page%64)))!=0;
 }
 constexpr bool next(U& offset) const noexcept {
  if(count>=W::PAGE_COUNT)return false;
  for(U j=0;j<BITMAP_WORDS;++j){
   if(occupied[j]==~U(0))continue;
   for(unsigned b=0;b<64;++b)if(!(occupied[j]&(U(1)<<b))){
    offset=(j*64+b)*W::PAGE_BYTES;return true;
   }
  }
  return false;
 }
};
static_assert(BITMAP_WORDS*8==131072);
// Rebuild allocation custody only from a contiguous content-verified prefix.
// Existing allocations are retained; no rollback or reuse on interruption.
// Caller supplies a fresh allocator for a full replay.
constexpr U replay(ALLOCATOR& alloc,const RECORD* e,const OBSERVED* i,
 const OBSERVED* c,const F::FRAME* data,U count) noexcept {
 if(!e||!i||!c||!data||count>W::PAGE_COUNT)return 0;
 U n=0;
 for(;n<count;++n){
  if(n&&(e[n-1].sequence==~U(0)||e[n].sequence!=e[n-1].sequence+1))break;
  if(recover(e[n],i[n],c[n],data+n)!=RECOVERY::CONTENT_VERIFIED||
     !alloc.reserve(e[n].page.offset))break;
 }
 return n;
}
// RELEASE_HOLD is declared once in BLOCKCHANGE_PAGEFILE.hpp.
}
