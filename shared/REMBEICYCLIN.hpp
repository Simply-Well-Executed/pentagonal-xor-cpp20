// SPDX-License-Identifier: 0BSD
#pragma once
#include "STICKYSLIDINGLONGA.hpp"
// REMBEICYCLIN: segmented exact reel coordinates. No silent counter wrap.
// Each segment contains 2^64 frames. Host may provision further limbs in a
// future protocol; this version has two limbs and explicitly exhausts.
namespace GLONASS::REMBEICYCLIN {
namespace L=::GLONASS::STICKYSLIDINGLONGA;
namespace R=L::R;
using U=R::U;
struct REEL { U segment{},frame{}; };
constexpr bool same(REEL a,REEL b) noexcept{return a.segment==b.segment&&a.frame==b.frame;}
constexpr bool less(REEL a,REEL b) noexcept{return a.segment<b.segment||(a.segment==b.segment&&a.frame<b.frame);}
constexpr bool next(REEL a,REEL& out) noexcept {
 if(a.frame!=L::MAX_STEP){out={a.segment,a.frame+1};return true;}
 if(a.segment==L::MAX_STEP)return false;
 out={a.segment+1,0};return true;
}
constexpr bool previous(REEL a,REEL& out) noexcept {
 if(a.frame){out={a.segment,a.frame-1};return true;}
 if(!a.segment)return false;
 out={a.segment-1,L::MAX_STEP};return true;
}
// Exact T^(segment*2^64+frame) via two-limb exponentiation. No truncation.
constexpr bool at(const R::FOLD& f,const R::STATE& origin,REEL n,R::STATE& out) noexcept {
 if(!R::valid(f)||!R::valid(origin,f.axes.dimension))return false;
 R::FOLD acc{};acc.axes=qaeaser::identity(f.axes.dimension);
 auto base=f;
 for(unsigned i=0;i<128;++i){
  const U word=i<64?n.frame:n.segment;
  if(((word>>(i%64))&1ULL)&&!L::compose(acc,base,acc))return false;
  if(i<127&&!L::compose(base,base,base))return false;
 }
 return R::apply(acc,origin,out);
}
struct CURSOR {
 U reel_id{}; R::P::PHAESTAR source{}; R::FOLD forward{},reverse{};
 R::STATE origin{}; REEL position{}; bool valid=false;
};
constexpr CURSOR make(U id,const R::P::PHAESTAR& p,const R::FOLD& f) noexcept {
 CURSOR c{};if(!id||!R::seed(p,c.origin)||!R::valid(f)||f.axes.dimension!=p.dimension||!R::inverse(f,c.reverse))return c;
 c.reel_id=id;c.source=p;c.forward=f;c.valid=true;return c;
}
constexpr bool verify(const CURSOR& c) noexcept {
 R::STATE origin{};R::FOLD reverse{};
 return c.valid&&c.reel_id&&R::seed(c.source,origin)&&R::equal(origin,c.origin)&&
 c.forward.axes.dimension==c.source.dimension&&R::inverse(c.forward,reverse)&&L::same_fold(reverse,c.reverse);
}
constexpr bool advance(CURSOR& c) noexcept {
 REEL n{};if(!verify(c)||!next(c.position,n))return false;c.position=n;return true;
}
// Separate 65-state sliding witness per reel; no shared mutable window.
struct WINDOW { REEL first{}; R::STATE frames[65]{}; unsigned count{}; bool valid=false; };
constexpr WINDOW window(const CURSOR& c) noexcept {
 WINDOW w{};if(!verify(c))return w;
 w.first=c.position;w.count=1;
 while(w.count<65){REEL p{};if(!previous(w.first,p))break;w.first=p;++w.count;}
 if(!at(c.forward,c.origin,w.first,w.frames[0]))return {};
 for(unsigned i=1;i<w.count;++i)if(!R::apply(c.forward,w.frames[i-1],w.frames[i]))return {};
 w.valid=true;return w;
}
inline constexpr bool RELEASE_HOLD=true;
}
