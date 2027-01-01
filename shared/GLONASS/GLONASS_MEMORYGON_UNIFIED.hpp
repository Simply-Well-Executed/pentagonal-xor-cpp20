// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HYBRIDIZER_MINZ_LIVE.hpp"
namespace GLONASS::MEMORYGON_UNIFIED {
namespace O=MEMORYGON_ORIGIN;
namespace G=MEMORYGON_GLITZYTING;
namespace L=UNICORN::HYBRIDIZER::MINZ_LIVE;
namespace B=L::B;
namespace M=L::M;
namespace S=L::S;
namespace H=L::H;
using U=O::U;
// Fixed backing, one accounting authority for this domain. No escaped
// directory or staging references. Host must account all external storage,
// stack, other owners and OS costs separately and serialize calls.
template<unsigned K,unsigned N> class OWNER {
 G::DIRECTORY<K,N> directory_{};
 L::STAGING staging_{};
 U base_{},total_{};
 unsigned banks_{};
public:
 OWNER() noexcept=default;
 OWNER(const OWNER&)=delete;OWNER& operator=(const OWNER&)=delete;
 bool initialize(U base,unsigned banks,U host) noexcept {
  constexpr U extra=sizeof(OWNER)-sizeof(G::DIRECTORY<K,N>)-sizeof(L::STAGING);
  if(base_||sizeof(OWNER)>O::BANK||host>O::BANK-sizeof(OWNER))return false;
  if(!directory_.initialize(base,banks,sizeof(staging_),host+extra))return false;
  base_=base;banks_=banks;total_=sizeof(OWNER)+host;return true;
 }
 U accounted_bytes() const noexcept{return total_;}
 U remaining() const noexcept{return base_?O::BANK-total_:0;}
 bool reserve(unsigned bank,U owner,G::HANDLE& out) noexcept {
  return base_&&directory_.reserve(bank,owner,out);
 }
 bool publish(G::HANDLE h,H::ID id,const H::PAGE& p) noexcept{return directory_.publish(h,id,p);}
 bool acquire(G::HANDLE h,unsigned consumer,G::LEASE& out) noexcept{return directory_.acquire(h,consumer,out);}
 bool release(G::LEASE l) noexcept{return directory_.release(l);}
 bool retire(G::HANDLE h) noexcept{return directory_.retire(h);}
 bool recycle(G::HANDLE h) noexcept{return directory_.recycle(h);}
 bool cancel(G::HANDLE h) noexcept{return directory_.cancel(h);}
 bool recover(const G::LEASE& a,const G::LEASE& b,U owner_a,U owner_b,
 const S::ROUTE& command,unsigned width,const S::CAPABILITY& cap,
 const UNICORN::HYBRIDIZER::CUSTODY& custody,const M::QUERY& q,
 const M::RESPONSE& received,const M::RESPONSE& witness,M::RESULT& out) noexcept {
  B::ROUTE ar{},br{};
  if(!base_||!B::bind(command,width,cap,custody,a.handle,base_,banks_,owner_a,q.word,ar)||
     !B::bind(command,width,cap,custody,b.handle,base_,banks_,owner_b,q.word,br))return false;
  return L::recover(directory_,ar,a,br,b,base_,banks_,owner_a,owner_b,width,cap,
    custody,q,received,witness,staging_,sizeof(staging_),out);
 }
};
// Checked aggregate admission across explicitly disjoint domains.
// Snapshot only: does not allocate, measure OS memory or enforce process cap.
constexpr bool aggregate(O::BUDGET b,U& out) noexcept {
 return O::accounted(1,b,out);
}
constexpr bool boundaries() noexcept {
 U v=17;
 return aggregate({O::BANK-4096,2048,1024,1024},v)&&v==O::BANK&&
 !aggregate({O::BANK,1,0,0},v)&&v==O::BANK&&
 !aggregate({~U{0},1,0,0},v)&&v==O::BANK;
}
static_assert(boundaries());
inline bool regression() noexcept {
 OWNER<2,1> o;G::HANDLE a{},b{},fresh{};G::LEASE al{},bl{};
 H::PAGE p{};M::RESULT out{};
 UNICORN::HYBRIDIZER::CUSTODY c;S::CAPABILITY cap{true,false};
 M::QUERY q{{S::OP::PENTIBIT,7,1,1,1},{9,1},{9,2},0,false};
 S::ROUTE command{};
 if(o.initialize(100,2,O::BANK-sizeof(o)+1)||o.initialize(100,2,~U{0})||
 !o.initialize(100,2,O::BANK-sizeof(o))||o.accounted_bytes()!=O::BANK||
 o.remaining()!=0||o.initialize(200,2,0)||!o.reserve(0,7,a)||!o.reserve(1,8,b))return false;
 p.word[0]=7;if(!o.publish(a,q.base,p))return false;
 p.word[0]=3;if(!o.publish(b,q.next,p)||!o.acquire(a,0,al)||!o.acquire(b,0,bl)||
 !S::calculate(q.request,8,cap,c,UNICORN::HYBRIDIZER::PATH::SOUTH,command))return false;
 M::RESPONSE w{q,{0,4}};
 if(!o.recover(al,bl,7,8,command,8,cap,c,q,w,w,out)||out.value!=3||
 o.recover(al,al,7,7,command,8,cap,c,q,w,w,out)||
 o.recover(al,bl,8,7,command,8,cap,c,q,w,w,out)||
 !o.retire(b)||o.recycle(b)||!o.release(bl)||!o.recycle(b)||!o.reserve(1,8,fresh)||
 o.recover(al,bl,7,8,command,8,cap,c,q,w,w,out)||out.value!=3||
 !o.cancel(fresh)||!o.release(al)||!o.retire(a)||!o.recycle(a))return false;
 return o.accounted_bytes()==O::BANK;
}
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
