// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_ECOPTIC_MAGISCALE.hpp"
namespace GLONASS::UNICORN::POINTERS {
namespace H=HAODA;
using U=H::U;
inline constexpr U CAP=ECOPTIC::CAP,PAGE_BYTES=4096;
struct HANDLE {U arena{},generation{};unsigned first{},count{};};
// One owner, one caller-supplied contiguous PAGE array. The owner must
// outlive this arena. All operations externally serialized. No raw pointer
// escapes: checked handles are resolved to actual pointers per access.
// Budget includes entire backing array (even idle pages), arena metadata,
// and declared external overhead. Not an OS-wide or cross-process cap.
template<unsigned N> class ARENA {
 static_assert(N>=1&&U(N)<=CAP/PAGE_BYTES);
 H::PAGE* base_{};
 U id_{},generation_{},overhead_{};
 U owner_[N]{};
 unsigned span_[N]{};
 bool ready_{};
 constexpr bool valid_handle(HANDLE h) const noexcept {
  if(!ready_||h.arena!=id_||!h.generation||!h.count||h.first>=N||
     h.count>N-h.first||span_[h.first]!=h.count)return false;
  for(unsigned i=0;i<h.count;++i)if(owner_[h.first+i]!=h.generation)return false;
  return true;
 }
public:
 constexpr ARENA() noexcept=default;
 ARENA(const ARENA&)=delete;ARENA& operator=(const ARENA&)=delete;
 constexpr bool bind(H::PAGE (&pages)[N],U id,U overhead) noexcept {
  if(ready_||!id||sizeof(ARENA)>CAP||sizeof(pages)>CAP-sizeof(ARENA)||
     overhead>CAP-sizeof(ARENA)-sizeof(pages))return false;
  base_=pages;id_=id;overhead_=overhead;ready_=true;return true;
 }
 constexpr U accounted_bytes() const noexcept {
  return ready_?sizeof(ARENA)+U(N)*PAGE_BYTES+overhead_:0;
 }
 constexpr bool reserve(unsigned count,HANDLE& out) noexcept {
  if(!ready_||!count||count>N||generation_==~U{0})return false;
  unsigned run=0;
  for(unsigned i=0;i<N;++i){
   run=owner_[i]?0:run+1;
   if(run==count){
    unsigned first=i+1-count;U g=++generation_;
    for(unsigned j=0;j<count;++j){owner_[first+j]=g;*(base_+first+j)={};}
    span_[first]=count;out={id_,g,first,count};return true;
   }
  }return false;
 }
 constexpr bool read(HANDLE h,unsigned index,H::PAGE& out) const noexcept {
  if(!valid_handle(h)||index>=h.count)return false;
  out=*(base_+h.first+index);return true;
 }
 constexpr bool write(HANDLE h,unsigned index,const H::PAGE& p) noexcept {
  if(!valid_handle(h)||index>=h.count)return false;
  *(base_+h.first+index)=p;return true;
 }
 constexpr bool release(HANDLE h) noexcept {
  if(!valid_handle(h))return false;
  for(unsigned j=0;j<h.count;++j){*(base_+h.first+j)={};owner_[h.first+j]=0;}
  span_[h.first]=0;return true;
 }
};
// Arena IDs must be unique over live and retained handle lifetimes.
// This is exclusive scratch storage, not a replacement for published
// MEMORYGON lease custody. Existing flight pools are not yet arena-backed.
constexpr bool regression() noexcept {
 H::PAGE pages[3]{},p{},out{};p.word[511]=42;
 ARENA<3> a;HANDLE x{},y{},z{};
 if(a.bind(pages,1,CAP)||!a.bind(pages,1,4096)||a.bind(pages,2,0)||
 !a.reserve(2,x)||!a.reserve(1,y)||a.reserve(1,z)||
 !a.write(x,1,p)||!a.read(x,1,out)||!H::equal(out,p)||
 a.write(x,2,p)||!a.release(x)||a.release(x)||a.read(x,1,out)||
 !a.reserve(2,z)||z.generation==x.generation||a.write(x,0,p))return false;
 auto forged=z;forged.count=1;
 if(a.release(forged)||!a.read(z,1,out)||out.word[511]!=0)return false;
 return a.release(z)&&a.release(y)&&a.accounted_bytes()<=CAP;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
