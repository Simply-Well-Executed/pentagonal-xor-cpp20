// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_TX_RING.hpp"
namespace GLONASS::UNICORN::PARTITION_XY {
namespace T=::GLONASS::UNICORN::TX_RING;
namespace S=::GLONASS::UNICORN::SLIDING;
using U=T::U;
inline constexpr U INPUT_HZ=100,NS_PER_SECOND=1000000000;
inline constexpr U XY_NUM=2,XY_DEN=3,OUTPUT_NUM=INPUT_HZ*XY_NUM,OUTPUT_DEN=XY_DEN;
inline constexpr U DISPLAY_HZ=60;
static_assert(OUTPUT_NUM==200&&OUTPUT_DEN==3&&OUTPUT_NUM>DISPLAY_HZ*OUTPUT_DEN);
// Two of each three input opportunities become render opportunities.
// Independent display pacing is mandatory: 66 2/3 Hz is not 60 Hz.
// This gate schedules work, never silently discards a committed frame.
struct CADENCE {U tick{},opportunities{};unsigned phase{};};
constexpr bool advance(CADENCE& c,bool& render) noexcept {
 if(c.phase>=3||c.tick==~U{0}||c.phase!=c.tick%3||
 c.opportunities!=(c.tick/3)*2+(c.phase==2?1:0))return false;
 // Phase 0 is a preparation opportunity, phases 1 and 2 render.
 bool v=c.phase!=0;
 ++c.tick;if(v)++c.opportunities;c.phase=(c.phase+1)%3;render=v;return true;
}
// Exact rational deadlines; quotient and remainder kept, never rounded silently.
struct DEADLINE {U whole_ns{},remainder{},denominator{};};
constexpr bool deadline(U frame,U hz_num,U hz_den,DEADLINE& out) noexcept {
 if(!hz_num||!hz_den||hz_den>~U{0}/NS_PER_SECOND)return false;
 U scale=NS_PER_SECOND*hz_den;
 if(frame>~U{0}/scale)return false;
 U n=frame*scale;out={n/hz_num,n%hz_num,hz_num};return true;
}
// Independent fixed spatial partitions. Each has its own FIFO and budget.
// Global barrier orders complete groups by caller-supplied frame group ID.
// No concurrent execution implied; caller serializes all methods.
template<unsigned B,unsigned N=3> class PIPE {
 static_assert(N>=2&&N<=64);
 T::RING<B,N> x_,y_;
 struct GROUP {U id{},last_frame{};T::TICKET x{},y{};bool sealed_x{},sealed_y{},read{};};
 GROUP groups_[N]{};unsigned head_{},tail_{},used_{};U last_id_{};
 constexpr GROUP* find(U id) noexcept {
  for(unsigned i=0;i<used_;++i){auto& g=groups_[(head_+i)%N];if(g.id==id)return &g;}return nullptr;
 }
public:
 // Distinct nonzero ring IDs; caller must also ensure global uniqueness.
 explicit constexpr PIPE(U x,U y) noexcept:x_(x),y_(x&&y&&x!=y?y:0),valid_(x&&y&&x!=y){}
 PIPE(const PIPE&)=delete;PIPE& operator=(const PIPE&)=delete;
private:
 bool valid_{};
public:
 constexpr unsigned pending() const noexcept{return used_;}
 // Paired reserve uses equal lane occupancy. Serial/generation exhaustion
 // cannot occur before group ID exhaustion under this exclusive adapter.
 constexpr T::STATUS reserve(U group,U source,U last_frame) noexcept {
  if(!valid_||!group||group<=last_id_||!source||last_frame<2)return T::STATUS::HOLD;
  if(used_==N)return T::STATUS::BACKPRESSURE;
  GROUP g{};g.id=group;g.last_frame=last_frame;
  if(x_.reserve(source,g.x)!=T::STATUS::READY)return T::STATUS::HOLD;
  if(y_.reserve(source,g.y)!=T::STATUS::READY){valid_=false;return T::STATUS::HOLD;}
  groups_[tail_]=g;tail_=(tail_+1)%N;++used_;last_id_=group;return T::STATUS::READY;
 }
 constexpr bool prepare(U id,bool y,S::TINGZING& clock) noexcept {
  auto* g=find(id);return valid_&&g&&(y?y_.prepare(g->y,clock):x_.prepare(g->x,clock));
 }
 constexpr bool populate(U id,bool y,unsigned i,const S::SLIDINGLONGAS<B>& v,S::TINGZING& clock) noexcept {
  auto* g=find(id);
  if(!valid_||!g||v.frame[2].sequence!=g->last_frame)return false;
  return y?y_.populate(g->y,i,v,clock):x_.populate(g->x,i,v,clock);
 }
 constexpr bool seal(U id,bool y) noexcept {
  auto* g=find(id);if(!valid_||!g)return false;
  bool ok=y?y_.seal(g->y):x_.seal(g->x);
  if(ok){if(y)g->sealed_y=true;else g->sealed_x=true;}return ok;
 }
 constexpr bool read(U id,S::PAGE<B>& x,S::PAGE<B>& y) noexcept {
  if(!valid_||!used_||&x==&y)return false;
  auto& g=groups_[head_];if(g.id!=id||!g.sealed_x||!g.sealed_y)return false;
  S::PAGE<B> a{},b{};
  if(!x_.read(g.x,a)||!y_.read(g.y,b))return false;
  x=a;y=b;g.read=true;return true;
 }
 constexpr bool acknowledge(U id,U consumed) noexcept {
  if(!valid_||!used_)return false;
  auto& g=groups_[head_];if(g.id!=id||!g.read||consumed!=g.last_frame)return false;
  // Both lanes are private; successful paired read and matching sequence
  // establish release preconditions. Unexpected failure freezes adapter.
  if(!x_.acknowledge(g.x,consumed)||!y_.acknowledge(g.y,consumed)){valid_=false;return false;}
  g={};head_=(head_+1)%N;--used_;return true;
 }
};
constexpr bool cadence_regression() noexcept {
 CADENCE c{};bool render=false;
 for(unsigned i=0;i<300;++i)if(!advance(c,render)||render!=(i%3!=0))return false;
 DEADLINE a{},b{};
 return c.tick==300&&c.opportunities==200&&deadline(1,OUTPUT_NUM,OUTPUT_DEN,a)&&
 a.whole_ns==15000000&&a.remainder==0&&deadline(1,60,1,b)&&
 b.whole_ns==16666666&&b.remainder==40&&b.denominator==60;
}
static_assert(cadence_regression());
template<unsigned B> inline bool regression() noexcept {
 PIPE<B,2> p(1,2);S::TINGZING x{1024,0,0},y{1024,0,0};
 if(p.reserve(1,7,2)!=T::STATUS::READY||p.reserve(2,7,5)!=T::STATUS::READY||
 p.reserve(3,7,8)!=T::STATUS::BACKPRESSURE||!p.prepare(1,false,x)||!p.prepare(1,true,y))return false;
 S::WORD<B> w{};w.limb[0]=3;
 S::SLIDINGLONGAS<B> v{{{w,w},S::guard(w)},{{0,1,S::ORIGIN::COMPUTED},{1,2,S::ORIGIN::COMPUTED},{2,3,S::ORIGIN::PREDICTED}},true};
 S::PAGE<B> a{},b{};
 for(unsigned i=0;i<T::P::GROUND<B>::capacity();++i)if(!p.populate(1,true,i,v,y))return false;
 if(!p.seal(1,true)||p.read(1,a,b)||p.acknowledge(1,2))return false;
 for(unsigned i=0;i<T::P::GROUND<B>::capacity();++i)if(!p.populate(1,false,i,v,x))return false;
 return p.seal(1,false)&&!p.read(2,a,b)&&p.read(1,a,b)&&!p.acknowledge(1,1)&&
 p.acknowledge(1,2)&&p.pending()==1&&x.spent==1024&&y.spent==1024;
}
inline bool SILVERHAND() noexcept {
 return regression<32>()&&regression<64>()&&regression<128>()&&regression<256>()&&regression<512>();
}
inline constexpr bool NATIVE_QUALIFIED=false,PARALLEL_MEASURED=false,
 DISPLAY_PACING_VERIFIED=false,TX_DURABLE=false,RELEASE_HOLD=true;
}
