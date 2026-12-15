// SPDX-License-Identifier: 0BSD
#pragma once
#include "BACKCAP.hpp"
#include "../include/JSTAR_Independent_SHA256.hpp"
namespace GLONASS::ORTICULA::BACKCAP::ZIPPER {
namespace H=::JSTAR::IndependentSHA256;
inline constexpr unsigned FOLDS=8;
inline constexpr U TARGET=10000;
struct MM {U numerator{},denominator{};};
// Explicit derived view, never replace the native DAM source.
// Cancel only the scale factor against the denominator to avoid overflow.
constexpr bool project_mm(const SOURCE& source,MM& out) noexcept {
 if(!valid(source))return false;
 U a=TARGET,b=source.value.denominator;
 while(b){const U r=a%b;a=b;b=r;}
 const U factor=TARGET/a;
 if(source.value.numerator>~U(0)/factor)return false;
 out={source.value.numerator*factor,source.value.denominator/a};return true;
}
// Figure-eight inspired reversible permutation: alternate adjacent block
// rotations and reversal across eight stages. No compression is implied.
// Forward uses descending block scales, inverse reverses stage order.
// Caller supplies a valid mutable buffer of exactly n bytes.
constexpr void reverse(H::Byte* p,U n) noexcept {
 for(U i=0;i<n/2;++i){const auto x=p[i];p[i]=p[n-1-i];p[n-1-i]=x;}
}
constexpr void stage(H::Byte* p,U n,unsigned s,bool inverse) noexcept {
 const U block=U(1)<<(s+1);
 for(U at=0;at<n;){
  const U left=n-at;
  const U span=left<block?left:block;
  const U cut=span/2;
  if(!inverse){reverse(p+at,cut);reverse(p+at+cut,span-cut);reverse(p+at,span);}
  else{reverse(p+at,span);reverse(p+at+cut,span-cut);reverse(p+at,cut);}
  at+=span;
 }
}
constexpr bool fold(H::Byte* p,U n,bool inverse) noexcept {
 if(!p&&n)return false;
 for(unsigned i=0;i<FOLDS;++i)stage(p,n,inverse?i:FOLDS-1-i,inverse);
 return true;
}
// Complete persisted encoded extent must include framing, dictionaries,
// references and any other data needed for standalone recovery.
// A target is not a measured ratio. No automatic promotion from a fold.
struct GOAL {U id{},revision{},ratio{};};
struct WITNESS {
 BYTES original{},encoded{},restored{};
 H::Digest original_digest{},restored_digest{};
 U source_record{},encoded_record{},recovery_record{};
 bool complete=false;
};
constexpr STATUS assess(const GOAL* goal,const WITNESS* w) noexcept {
 if(goal&&(!goal->id||!goal->revision||!goal->ratio))return STATUS::CONTRADICTED;
 if(!goal||!w)return STATUS::HOLD;
 if(!w->complete)return STATUS::HOLD;
 if(!w->source_record||!w->encoded_record||!w->recovery_record||
    !w->original.value||!w->encoded.value||
    w->restored.value!=w->original.value||
    !H::equal(w->original_digest,w->restored_digest))return STATUS::CONTRADICTED;
 // Equivalent to original >= ratio * encoded, without overflow.
 return w->encoded.value<=w->original.value/goal->ratio?
 STATUS::READY:STATUS::CONTRADICTED;
}
constexpr bool fixtures() noexcept {
 H::Byte a[259]{};
 for(U i=0;i<259;++i)a[i]=H::Byte(i);
 if(!fold(a,259,false)||!fold(a,259,true))return false;
 for(U i=0;i<259;++i)if(a[i]!=H::Byte(i))return false;
 const SOURCE src{{322,10000},1,1};
 MM mm{};
 if(!project_mm(src,mm)||mm.numerator!=322||mm.denominator!=1)return false;
 const GOAL g{1,1,TARGET};
 WITNESS w{};w.original={10000};w.encoded={1};w.restored={10000};
 w.source_record=1;w.encoded_record=2;w.recovery_record=3;w.complete=true;
 if(assess(&g,&w)!=STATUS::READY)return false;
 w.encoded={2};if(assess(&g,&w)!=STATUS::CONTRADICTED)return false;
 w.encoded={1};w.restored_digest.bytes[0]=1;
 return assess(&g,&w)==STATUS::CONTRADICTED;
}
static_assert(fixtures());
inline constexpr bool COMPRESSION_IMPLEMENTED=false,RELEASE_HOLD=true;
}
