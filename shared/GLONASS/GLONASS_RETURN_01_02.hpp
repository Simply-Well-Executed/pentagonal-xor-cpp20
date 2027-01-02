// SPDX-License-Identifier: 0BSD
#pragma once
#include "../SILVERTHREAD_03_REVISION_04.hpp"
namespace GLONASS::RETURN_CHECKPOINT {
namespace S=JEWLIESTLONSTAR::SILVERTHREAD_03;
namespace R=S::REVISION_04;
using I=long long;
struct FRACTION { I num,den; };
struct NORMALIZATION { I baseline,scale; };
struct VIEW { FRACTION coordinate; I raw; bool valid; };
// Bounded integer inputs; exact rational output, no division or rounding.
constexpr VIEW NORMALIZE(I x,NORMALIZATION p) noexcept {
 if(x<-1000000||x>1000000||p.baseline<-1000000||
 p.baseline>1000000||p.scale<1||p.scale>1000000)return {};
 return {{x-p.baseline,p.scale},x,true};
}
constexpr bool RESTORE(VIEW v,NORMALIZATION p) noexcept {
 const auto expected=NORMALIZE(v.raw,p);
 return v.valid&&expected.valid&&v.coordinate.den==expected.coordinate.den&&
 v.coordinate.num==expected.coordinate.num;
}
struct DISPERSION { FRACTION left,right,cross,core; bool valid; };
// Checkpoint 02: reuse the original audited fixture, not a new source ledger.
constexpr DISPERSION CHECKPOINT_02(NORMALIZATION p) noexcept {
 if(!NORMALIZE(1,p).valid)return {};
 S::LONGA a{1,1,1,4,{},true},b{1,1,1,5,{},true};
 for(unsigned i=0;i<4;++i)a.records[i]={1,i+1ULL,1,static_cast<I>(i+1)};
 for(unsigned i=0;i<5;++i)b.records[i]={1,i+5ULL,1,static_cast<I>(i+5)};
 constexpr I x[]{1,2,3,4,5,6,7,8,9};
 const auto claim=JEWLIESTLONSTAR::DORSEL(x);
 const auto audit=R::AUDIT<9>(a,b,claim);
 if(!audit.bond)return {};
 const I d=p.scale*p.scale;
 const auto c=audit.composition;
 return {{c.left,d},{c.right,d},{c.cross,d},{claim.A,d},true};
}
constexpr bool fixtures() noexcept {
 const auto r=CHECKPOINT_02({5,1});
 if(!r.valid||r.left.num!=20||r.right.num!=50||r.cross.num!=470||r.core.num!=540)return false;
 const auto n=CHECKPOINT_02({5,2});
 if(!n.valid||n.core.den!=4||n.left.num+n.right.num+n.cross.num!=n.core.num)return false;
 for(I i=1;i<=9;++i)if(!RESTORE(NORMALIZE(i,{5,2}),{5,2}))return false;
 auto v=NORMALIZE(1,{5,2});++v.coordinate.num;
 return !RESTORE(v,{5,2})&&!CHECKPOINT_02({5,0}).valid&&
 !NORMALIZE(1000001,{5,2}).valid&&!CHECKPOINT_02({5,-1}).valid;
}
static_assert(fixtures());
// This is a synthetic arithmetic fixture, not clinical or economic evidence.
// Native MSVC qualification pending.
}
