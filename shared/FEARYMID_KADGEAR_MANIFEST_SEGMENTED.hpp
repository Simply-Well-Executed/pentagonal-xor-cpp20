// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_MANIFEST_ADVERSARIAL.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::MANIFEST_SEGMENTED {
namespace D=MANIFEST_ADVERSARIAL; namespace A=D::A; namespace Q=D::Q;
namespace V=D::V; namespace T=D::T; namespace C=D::C; namespace J=D::J;
using STATUS=D::STATUS;
inline constexpr bool RELEASE_HOLD=true,NATIVE_WRITE_ENABLED=false;
constexpr U MAX_ROWS=4096,WINDOW=32;
struct SEGMENT { U manifest,first,count; D::SLOT rows[WINDOW]{}; };
struct BOUNDARY { U manifest,first,count,watermark; T::HEAD before,after; };
constexpr bool same_boundary(const BOUNDARY& a,const BOUNDARY& b) noexcept {
 return a.manifest==b.manifest&&a.first==b.first&&a.count==b.count&&
 a.watermark==b.watermark&&A::K::same_head(a.before,b.before)&&A::K::same_head(a.after,b.after);
}
// The vault is a separately retained, immutable exact reference, not
// either live provider. Its stability and independence are external premises.
// Segment boundaries use global indices, not locally renumbered revisions.
template<class Vault,class Observed,class Expected,class Frames,class BoundaryA,class BoundaryB>
constexpr STATUS admit(const T::HEAD& root,const T::HEAD& endpoint,U manifest,
 U observed_custody,U expected_custody,U vault_custody,U final_watermark,
 Vault& vault,Observed& observed,Expected& expected,Frames& frames,
 BoundaryA& boundary_a,BoundaryB& boundary_b,const J::EVIDENCE& evidence,
 BUDGET& window,Q::CAPACITY& scan_capacity,T::HEAD& out) noexcept {
 if(!manifest||!root.epoch||root.revision||root.last_receipt||
 endpoint.epoch!=root.epoch||endpoint.revision>MAX_ROWS||
 !T::same(root.active,root.active)||!T::same(endpoint.active,endpoint.active)||
 window.used||window.limit>WINDOW)return STATUS::REJECTED;
 STATUS result=STATUS::MODEL_ACK;
 if(!observed_custody||!expected_custody||!vault_custody||
 observed_custody==expected_custody||observed_custody==vault_custody||
 expected_custody==vault_custody)result=STATUS::HOLD;
 if(J::PENTAGONAL_XAND(evidence)==J::STATUS::REJECTED)return STATUS::REJECTED;
 if(!window.limit)return STATUS::HOLD;
 const U width=window.limit;
 T::HEAD previous=root;U watermark=0;bool continuity=true;
 for(U first=0;first<endpoint.revision;){
  const U count=endpoint.revision-first<width?endpoint.revision-first:width;
  if(!FEARYMID::reserve(window,count))return STATUS::HOLD;
  SEGMENT segment{};segment.manifest=manifest;segment.first=first;segment.count=count;
  const auto start=previous;bool local_complete=continuity;
  for(U j=0;j<count;++j){
   const U i=first+j;auto& ref=segment.rows[j];D::SLOT a{},b{};
   if(!D::read(vault,i,ref)||!D::read(observed,i,a)||!D::read(expected,i,b)){
    result=STATUS::REJECTED;break;
   }
   if((a.present&&ref.present&&!D::same_slot(manifest,i,a,ref))||
      (b.present&&ref.present&&!D::same_slot(manifest,i,b,ref))||
      (a.present&&b.present&&!D::same_slot(manifest,i,a,b))){
    result=STATUS::REJECTED;break;
   }
   if(!a.present||!b.present||!ref.present)result=D::combine(result,STATUS::HOLD);
   result=D::combine(result,D::inspect(root.epoch,i,ref.present?ref:a.present?a:b,frames,evidence));
   if(result==STATUS::REJECTED)break;
   if(!ref.present){local_complete=false;continuity=false;continue;}
   V::REQUEST r{};bool zero=false;
   if(!Q::decode(ref.entry.primary,r,zero)||r.tx.revision!=i+1||r.tx.epoch!=root.epoch||
     (continuity&&!T::same(previous.active,r.tx.before))||
     !A::chronology(watermark,ref.entry.trace,r.tx.operation==T::OP::OBLITERATION,ref.checkpoint)){
    result=STATUS::REJECTED;break;
   }
   if(ref.checkpoint.bytes.size){
    A::K::CHECKPOINT cp{};
    if(!A::decode_checkpoint(ref.checkpoint.bytes,cp)||cp.manifest!=manifest){
     result=STATUS::REJECTED;break;
    }
   }
   previous={root.epoch,i+1,ref.entry.trace.close,r.tx.after};
  }
  // Re-read all three sources before releasing this exact window.
  if(result!=STATUS::REJECTED)for(U j=0;j<count;++j){
   D::SLOT a{},b{},v{};const U i=first+j;const auto& ref=segment.rows[j];
   if(!D::read(vault,i,v)||!D::read(observed,i,a)||!D::read(expected,i,b)||
      !D::same_slot(manifest,i,v,ref)||
      (a.present&&ref.present&&!D::same_slot(manifest,i,a,ref))||
      (b.present&&ref.present&&!D::same_slot(manifest,i,b,ref))||
      (a.present&&b.present&&!D::same_slot(manifest,i,a,b))){
    result=STATUS::REJECTED;break;
   }
   if(!a.present||!b.present)result=D::combine(result,STATUS::HOLD);
  }
  if(result!=STATUS::REJECTED){
   BOUNDARY a{},b{};unsigned x=boundary_a(first,count,a),y=boundary_b(first,count,b);
   if(x>1||y>1||(x&&y&&!same_boundary(a,b)))result=STATUS::REJECTED;
   else if(!x||!y||!local_complete)result=D::combine(result,STATUS::HOLD);
   else{
    BOUNDARY canonical{manifest,first,count,watermark,start,previous};
    if(!same_boundary(a,canonical))result=STATUS::REJECTED;
   }
  }
  if(!FEARYMID::release(window,count))return STATUS::REJECTED;
  if(result==STATUS::REJECTED)return result;
  first+=count;
 }
 D::SLOT extra{};
 if(!D::read(vault,endpoint.revision,extra)||extra.present||
    !D::read(observed,endpoint.revision,extra)||extra.present||
    !D::read(expected,endpoint.revision,extra)||extra.present)return STATUS::REJECTED;
 if(result!=STATUS::MODEL_ACK)return result;
 if(!A::K::same_head(previous,endpoint)||watermark!=final_watermark)return STATUS::REJECTED;
 // Full chain pass, including historical lookups, uses vault as authority.
 // Live reads are always compared to vault, including after segment eviction.
 bool conflict=false;
 auto checked=[&](U i,V::ENTRY& e,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  D::SLOT a{},b{},v{};
  if(!D::read(vault,i,v)||!D::read(observed,i,a)||!D::read(expected,i,b)){
   conflict=true;return 2;
  }
  if(i>=endpoint.revision){if(v.present||a.present||b.present){conflict=true;return 2;}return 0;}
  if((a.present&&v.present&&!D::same_slot(manifest,i,a,v))||
     (b.present&&v.present&&!D::same_slot(manifest,i,b,v))||
     (a.present&&b.present&&!D::same_slot(manifest,i,a,b))){conflict=true;return 2;}
  if(!a.present||!b.present||!v.present)return 0;
  e=v.entry;cp=v.checkpoint;return 1;
 };
 T::HEAD candidate{};
 auto status=A::admit(root,endpoint,manifest,observed_custody,vault_custody,
 final_watermark,checked,vault,frames,evidence,scan_capacity,candidate);
 if(conflict)return STATUS::REJECTED;
 if(status==STATUS::MODEL_ACK)out=candidate;
 return status;
}
// Exhaustive nine ternary lanes: 0 missing, 1 match, 2 contradiction.
// Independent oracle counts missing and conflicting lanes.
constexpr bool ternary_faults() noexcept {
 for(unsigned n=0;n<19683;++n){
  unsigned q=n,missing=0,bad=0;STATUS s=STATUS::MODEL_ACK;
  for(unsigned i=0;i<9;++i){
   unsigned d=q%3;q/=3;missing+=d==0;bad+=d==2;
   s=D::combine(s,d==0?STATUS::HOLD:d==1?STATUS::MODEL_ACK:STATUS::REJECTED);
  }
  if(s!=(bad?STATUS::REJECTED:missing?STATUS::HOLD:STATUS::MODEL_ACK))return false;
 }
 return true;
}
constexpr bool fixtures() noexcept {
 GENOME g{{1,2,3,4},10,VERSION,0,{}};CELL c{};
 if(!FEARYMID::decode(1,c)||!append(g,g.axis,10,c))return false;
 T::SNAPSHOT a{g,{7,1,{1,2,3},Q::L::LINK_KIND::SYMBOLIC}};
 T::HEAD root{8,0,0,a},endpoint{8,4096,20480,a};
 U substitute=~U{0},gap=~U{0},bad_boundary=~U{0};
 // On-demand synthetic fixture; no 4096-row array.
 auto vault=[&](U i,V::ENTRY& e,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  if(i>=4096)return 0;
  T::HEAD h{8,i,5*i,a};T::REQUEST r{T::OP::STASIS,8,i+1,100+i,0,a,a};
  e={};cp={};if(!V::prepare(h,{r,0},{},e.primary))return 2;
  e.witness=e.primary;e.primary_custody=1;e.witness_custody=2;e.fresh=true;
  e.trace={5*i+1,5*i+2,0,0,0,0,5*i+3,5*i+4,5*i+5};return 1;
 };
 auto live=[&](U i,V::ENTRY& e,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  if(i==gap)return 0;auto s=vault(i,e,cp);
  if(s==1&&i==substitute)++e.trace.close;return s;
 };
 auto boundary=[&](U first,U count,BOUNDARY& b) constexpr noexcept ->unsigned {
  b={9,first,count,5*(first+count),{8,first,5*first,a},
   {8,first+count,5*(first+count),a}};return 1;
 };
 auto witness_boundary=[&](U first,U count,BOUNDARY& b) constexpr noexcept ->unsigned {
  boundary(first,count,b);if(first==bad_boundary)++b.watermark;return 1;
 };
 auto frames=[&](U i,unsigned k,Q::M::FRAME& f) constexpr noexcept ->unsigned {
  V::ENTRY e{};A::CHECKPOINT_RECORD cp{};if(vault(i,e,cp)!=1)return 0;
  if(k>=(e.primary.size+63)/64)return 0;
  return Q::fold_block(e.primary,2,i+1,k,f)?1:2;
 };
 J::EVIDENCE ev{};for(auto& x:ev.lane)x=J::WITNESS::VERIFIED;
 BUDGET window{0,32};Q::CAPACITY cap{{0,2}};T::HEAD out{};
 // Short chain uses bounded providers with explicit endpoint.
 endpoint={8,65,325,a};
 auto v=[&](U i,V::ENTRY& e,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  return i<endpoint.revision?vault(i,e,cp):0;
 };
 auto l=[&](U i,V::ENTRY& e,A::CHECKPOINT_RECORD& cp) constexpr noexcept ->unsigned {
  return i<endpoint.revision?live(i,e,cp):0;
 };
 auto run=[&]() constexpr noexcept {
  return admit(root,endpoint,9,10,11,12,5*endpoint.revision,v,l,l,frames,
   boundary,witness_boundary,ev,window,cap,out);
 };
 if(run()!=STATUS::MODEL_ACK||window.used)return false;
 substitute=32;if(run()!=STATUS::REJECTED)return false;substitute=~U{0};
 gap=1;bad_boundary=32;if(run()!=STATUS::REJECTED)return false;
 gap=~U{0};bad_boundary=~U{0};
 if(!FEARYMID::resize(window,16,WINDOW)||run()!=STATUS::MODEL_ACK)return false;
 if(!FEARYMID::resize(window,0,WINDOW)||run()!=STATUS::HOLD)return false;
 return ternary_faults()&&!window.used;
}
// Separate costly capacity fixture; caller invokes under native qualification.
// Main fixture uses 65 revisions to exercise two full windows and a tail.
}
