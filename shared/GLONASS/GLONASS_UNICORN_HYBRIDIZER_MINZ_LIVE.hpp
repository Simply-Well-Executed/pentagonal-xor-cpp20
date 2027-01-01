// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_OCTAPLEX_BANK.hpp"
namespace GLONASS::UNICORN::HYBRIDIZER::MINZ_LIVE {
namespace B=OCTAPLEX_BANK;
namespace M=MINZ;
namespace G=B::G;
namespace H=B::H;
namespace S=SHORTCODE;
// One caller-owned reusable page, not a new memory owner.
// External serialization covers both leases and command custody for the call.
// Directory initialization must charge this staging separately from backing.
struct STAGING {H::PAGE page{};};
static_assert(sizeof(STAGING)==4096);
template<unsigned K,unsigned N> bool recover(const G::DIRECTORY<K,N>& directory,
 const B::ROUTE& base_route,const G::LEASE& base_lease,
 const B::ROUTE& next_route,const G::LEASE& next_lease,
 U arena_base,unsigned banks,U base_owner,U next_owner,unsigned width,
 const S::CAPABILITY& cap,const CUSTODY& custody,const M::QUERY& q,
 const M::RESPONSE& received,const M::RESPONSE& witness,
 STAGING& staging,U reserved_staging,M::RESULT& out) noexcept {
 if(reserved_staging<sizeof(STAGING)||reserved_staging>B::O::BANK||
 directory.accounted_bytes()<sizeof(directory)||
 reserved_staging>directory.accounted_bytes()-sizeof(directory)||
 !M::valid(q)||base_route.word!=q.word||next_route.word!=q.word)return false;
 auto bound=q;bound.request=base_route.command.request;
 if(!M::same(bound,q))return false;
 bound.request=next_route.command.request;
 if(!M::same(bound,q)||base_route.command.custody.path!=next_route.command.custody.path||
 G::J::P::same(base_route.page.local.token,next_route.page.local.token))return false;
 if(!B::read(directory,base_route,base_lease,arena_base,banks,base_owner,width,cap,custody,q.base,staging.page))return false;
 M::LOCAL_SCALAR base{q.base,q.word,staging.page.word[q.word]};
 if(!B::read(directory,next_route,next_lease,arena_base,banks,next_owner,width,cap,custody,q.next,staging.page))return false;
 M::LOCAL_SCALAR next{q.next,q.word,staging.page.word[q.word]};
 M::RESULT candidate{};
 if(!M::retrieve(q,q.reverse?next:base,received,witness,custody,
 base_route.command.custody.path,width,candidate)||
 candidate.value!=(q.reverse?base.value:next.value))return false;
 auto reverse=q;reverse.reverse=!q.reverse;
 auto r=received;auto w=witness;r.query=reverse;w.query=reverse;
 M::RESULT back{};
 if(!M::retrieve(reverse,q.reverse?base:next,r,w,custody,
 base_route.command.custody.path,width,back)||
 back.value!=(q.reverse?next.value:base.value))return false;
 out=candidate;return true;
}
inline bool regression() noexcept {
 G::DIRECTORY<2,1> d;CUSTODY c;S::CAPABILITY cap{true,false};
 G::HANDLE a{},b{},fresh{};G::LEASE al{},bl{};
 H::PAGE p{};STAGING staging{};M::RESULT out{};
 M::QUERY q{{S::OP::PENTIBIT,7,1,1,1},{9,1},{9,2},511,false};
 S::ROUTE command{};B::ROUTE ar{},br{};
 if(!d.initialize(100,2,sizeof(STAGING),0)||!d.reserve(0,7,a)||!d.reserve(1,8,b))return false;
 p.word[511]=21;if(!d.publish(a,q.base,p))return false;
 p.word[511]=99;if(!d.publish(b,q.next,p)||!d.acquire(a,0,al)||!d.acquire(b,0,bl)||
 !S::calculate(q.request,8,cap,c,PATH::SOUTH,command)||
 !B::bind(command,8,cap,c,a,100,2,7,511,ar)||
 !B::bind(command,8,cap,c,b,100,2,8,511,br))return false;
 M::RESPONSE w{q,{0,21ULL^99ULL}};
 auto run=[&](const M::RESPONSE& r,const M::RESPONSE& expected,U bytes) noexcept {
  return recover(d,ar,al,br,bl,100,2,7,8,8,cap,c,q,r,expected,staging,bytes,out);
 };
 if(!run(w,w,4096)||out.value!=99||run(w,w,4095)||out.value!=99)return false;
 auto bad=w;bad.pair.current^=1;
 if(run(bad,w,4096)||run(bad,bad,4096)||out.value!=99)return false;
 q.reverse=true;w.query=q;
 if(!run(w,w,4096)||out.value!=21||!H::same(out.id,q.base))return false;
 if(!d.retire(b)||!run(w,w,4096)||!d.release(bl)||run(w,w,4096)||out.value!=21||
 !d.recycle(b)||!d.reserve(1,8,fresh)||run(w,w,4096)||!d.cancel(fresh))return false;
 if(!c.transfer({1,PATH::SOUTH,PATH::NORTH,1,true,true})||run(w,w,4096))return false;
 return d.release(al)&&d.retire(a)&&d.recycle(a)&&out.value==21;
}
inline constexpr bool NATIVE_QUALIFIED=false,PROCESS_CAP_ENFORCED=false,RELEASE_HOLD=true;
}
