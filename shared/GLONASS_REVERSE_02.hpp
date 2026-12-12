// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_RETURN_01_02.hpp"
#include "GLONASS_REVERSE_03.hpp"
namespace DAVINCI::REACTOR::MASKGASGASGAS {
namespace R=::GLONASS::RETURN_CHECKPOINT;
using I=R::I;
using U=unsigned long long;
enum class STATE { NOT_EVALUATED, PASS, FAIL, INCOMPLETE };
enum class REASON { INPUT_MISSING, NONE, DOMAIN_INVALID, DUPLICATE_ID, RECONSTRUCTION_MISMATCH, NATIVE_TEST_NOT_RUN };
struct CHANNEL { U id{}; I raw{}; R::NORMALIZATION normalization{}; };
struct SOURCE { CHANNEL channel[9]{}; };
struct RECEIPT {
 SOURCE source{};
 R::VIEW view[9]{};
 STATE state=STATE::NOT_EVALUATED;
 REASON reason=REASON::INPUT_MISSING;
 unsigned evaluated{};
 bool conjunction=true;
};
constexpr bool RESTORE(R::VIEW v,R::NORMALIZATION p,I& output) noexcept {
 if(!R::RESTORE(v,p))return false;
 // The canonical verification bounds numerator, denominator and scale.
 const I n=v.coordinate.num*p.scale;
 if(n%v.coordinate.den)return false;
 const I x=n/v.coordinate.den+p.baseline;
 if(x!=v.raw)return false;
 output=x;return true;
}
constexpr RECEIPT NORMALIZE(const SOURCE& source) noexcept {
 RECEIPT w{};w.source=source;
 R::VIEW candidate[9]{};
 for(unsigned i=0;i<9;++i){
  const auto c=source.channel[i];
  if(!c.id){w.state=STATE::INCOMPLETE;w.reason=REASON::INPUT_MISSING;return w;}
  for(unsigned j=0;j<i;++j)if(c.id==source.channel[j].id){
   w.state=STATE::FAIL;w.reason=REASON::DUPLICATE_ID;w.conjunction=false;return w;
  }
  candidate[i]=R::NORMALIZE(c.raw,c.normalization);
  if(!candidate[i].valid){w.state=STATE::FAIL;w.reason=REASON::DOMAIN_INVALID;w.conjunction=false;return w;}
  I restored{};
  if(!RESTORE(candidate[i],c.normalization,restored)||restored!=c.raw){
   w.state=STATE::FAIL;w.reason=REASON::RECONSTRUCTION_MISMATCH;w.conjunction=false;return w;
  }
  ++w.evaluated;
 }
 for(unsigned i=0;i<9;++i)w.view[i]=candidate[i];
 w.state=STATE::PASS;w.reason=REASON::NONE;return w;
}
constexpr bool VERIFY(const RECEIPT& w,const SOURCE& expected) noexcept {
 if(w.state!=STATE::PASS||w.reason!=REASON::NONE||!w.conjunction||w.evaluated!=9)return false;
 auto q=NORMALIZE(expected);
 if(q.state!=STATE::PASS)return false;
 for(unsigned i=0;i<9;++i){
  auto a=w.source.channel[i],b=expected.channel[i];
  if(a.id!=b.id||a.raw!=b.raw||a.normalization.baseline!=b.normalization.baseline||
     a.normalization.scale!=b.normalization.scale)return false;
  I restored{};
  if(!RESTORE(w.view[i],b.normalization,restored)||restored!=b.raw)return false;
 }
 return true;
}
struct PREVIEW { I raw,baseline,scale; int rotation; bool reverse; };
inline constexpr PREVIEW SELECTED{5,-8,3,180,false};
constexpr SOURCE FIXTURE() noexcept {
 SOURCE s{};
 for(unsigned i=0;i<9;++i)s.channel[i]={i+1,SELECTED.raw,{SELECTED.baseline,SELECTED.scale}};
 return s;
}
constexpr bool fixtures() noexcept {
 auto s=FIXTURE();auto w=NORMALIZE(s);
 if(!VERIFY(w,s)||w.view[0].coordinate.num!=13||w.view[0].coordinate.den!=3)return false;
 I x{};if(!RESTORE(w.view[0],s.channel[0].normalization,x)||x!=5)return false;
 auto bad=w;++bad.view[0].coordinate.num;
 if(VERIFY(bad,s))return false;
 s.channel[8].normalization.scale=0;
 auto reject=NORMALIZE(s);
 if(reject.state!=STATE::FAIL||reject.reason!=REASON::DOMAIN_INVALID||reject.view[0].valid)return false;
 s=FIXTURE();s.channel[8].id=1;
 if(NORMALIZE(s).reason!=REASON::DUPLICATE_ID)return false;
 s=FIXTURE();s.channel[8].id=0;
 return NORMALIZE(s).state==STATE::INCOMPLETE&&RECEIPT{}.conjunction;
}
static_assert(fixtures());
}
// Abstract game coordinate descriptors only: no physical ballistics,
// targeting, launch mechanics, trajectory solver or hardware control.
