/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_BM02_02_SEED_LINEAGE_R01.hpp"
namespace {
namespace L=SWE::BIOFIZZ::BM02_02_SEED_LINEAGE_R01;
namespace R=L::R;using W=L::W;using U=L::U;using S=L::Status;
constexpr U solo[]={0x11eee000003ULL,0x222000120ULL,0x444001040ULL,0x888010084ULL,0x200e000120ULL,0x10002000003ULL,0x4002404ULL,0x8020800ULL,0x40e0001040ULL,0x20002400ULL,0x10040000003ULL,0x80048000ULL,0x8e00010080ULL,0x200020800ULL,0x400048000ULL,0x10800000003ULL};
constexpr R::Input source={4LL,{{{1LL,0LL},{}},{{1LL,0LL},{}},{{1LL,0LL},{}},{{-1LL,0LL},{}}}};
constexpr U bit(W k) noexcept {return 1ULL<<static_cast<U>(k);}
void flip(R::Witness& w,W k) noexcept {auto& v=w.joint[k/4LL][k%4LL].re.a;v=-v;}
bool suite() noexcept {
 R::Witness b{};if(R::evaluate(source,b)!=R::Status::candidate_only)return false;
 const R::Witness saved=b;W pairs=0LL,masked=0LL,joint=0LL,shared=0LL;
 const auto clean=L::trace(source,b,b,0ULL);
 if(clean.status!=S::attributed_candidate||clean.observed_failures||clean.seeds)return false;
 for(W i=0LL;i<16LL;++i){
  R::Witness m=b;flip(m,i);const R::Witness before=m;
  const auto r=L::trace(source,b,m,bit(i));
  if(r.status!=S::attributed_candidate||r.observed_failures!=solo[i]||r.masked||r.joint_only||
     !R::same(m,before)||!R::same(b,saved))return false;
  for(W e=0LL;e<41LL;++e){
   const auto& c=r.child[e];const bool f=(solo[i]&bit(e))!=0ULL;
   if(c.disturbed!=f||c.isolated_seeds!=(f?bit(i):0ULL)||(c.isolated_seeds&~c.structural_seeds))return false;
  }
  if(L::trace(source,b,m,0ULL).status!=S::seed_mismatch)return false;
  for(W j=i+1LL;j<16LL;++j){
   R::Witness x=m;flip(x,j);const R::Witness original=x;
   const auto q=L::trace(source,b,x,bit(i)|bit(j));
   if(q.status!=S::attributed_candidate||!R::same(x,original)||!R::same(b,saved))return false;
   const U u=solo[i]|solo[j];if(q.masked!=(u&~q.observed_failures)||q.joint_only!=(q.observed_failures&~u))return false;
   for(W e=0LL;e<41LL;++e){const U eb=bit(e);const auto& c=q.child[e];
    const U want=((solo[i]&eb)?bit(i):0ULL)|((solo[j]&eb)?bit(j):0ULL);
    if(c.isolated_seeds!=want||(want&~c.structural_seeds)||
       (c.disturbed&&c.structural_seeds==0ULL))return false;}
   if(q.masked)++masked;if(q.joint_only)++joint;
   if(q.observed_failures&solo[i]&solo[j])++shared;++pairs;
  }
 }
 R::Witness x=b;x.xx.a+=1LL;if(L::trace(source,b,x,0ULL).status!=S::metadata_changed)return false;
 x=b;x.joint[0][0].re.a=9223372036854775807LL;
 if(L::trace(source,b,x,1ULL).status!=S::observed_rejected)return false;
 if(L::trace(source,x,b,1ULL).status!=S::baseline_rejected)return false;
 if(L::trace(source,b,b,1ULL<<63ULL).status!=S::seed_mismatch)return false;
 return pairs==120LL&&masked==47LL&&joint==4LL&&shared==6LL;
}
}
int main(){return suite()&&L::RELEASE_HOLD&&!L::NATIVE_QUALIFIED&&!L::INDEPENDENT_PENCE?0:1;}
