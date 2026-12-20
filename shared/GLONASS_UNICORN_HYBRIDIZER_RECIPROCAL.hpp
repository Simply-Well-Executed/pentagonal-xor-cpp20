// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HYBRIDIZER_MINZ.hpp"
namespace GLONASS::UNICORN::HYBRIDIZER::RECIPROCAL {
namespace S=SHORTCODE;
namespace M=MINZ;
// Serialized local scalar execution, not authentication or cryptographic inversion.
// Both endpoint scalars are retained by the caller as independent expectations.
constexpr bool execute(const S::ROUTE& route,unsigned width,const S::CAPABILITY& cap,
 const CUSTODY& custody,const M::QUERY& q,const M::LOCAL_SCALAR& base,
 const M::LOCAL_SCALAR& target,const M::RESPONSE& received,
 const M::RESPONSE& witness,M::RESULT& out) noexcept {
 S::ROUTE expected{};
 if(q.reverse||route.engine!=S::ENGINE::CPU||
 !S::calculate(route.request,width,cap,custody,route.custody.path,expected)||
 expected.engine!=route.engine||expected.custody.partition!=route.custody.partition||
 expected.custody.generation!=route.custody.generation||!custody.permits(route.custody))return false;
 auto bound=q;bound.request=route.request;
 if(!M::same(bound,q)||!M::H::same(target.id,q.next)||target.word!=q.word)return false;
 M::RESULT forward{},back{};
 if(!M::retrieve(q,base,received,witness,custody,route.custody.path,width,forward)||
 forward.value!=target.value)return false;
 auto reverse=q;reverse.reverse=true;
 auto r=received;auto w=witness;r.query=reverse;w.query=reverse;
 if(!M::retrieve(reverse,target,r,w,custody,route.custody.path,width,back)||
 back.value!=base.value||!M::H::same(back.id,base.id))return false;
 out=forward;return true;
}
constexpr bool regression() noexcept {
 CUSTODY c;S::CAPABILITY cap{true,false};S::ROUTE route{};
 M::QUERY q{{S::OP::PENTIBIT,7,1,1,1},{9,1},{9,2},0,false};
 M::LOCAL_SCALAR a{q.base,0,7},b{q.next,0,3};
 M::RESPONSE w{q,{0,4}};M::RESULT out{};
 if(!S::calculate(q.request,8,cap,c,PATH::SOUTH,route)||
 !execute(route,8,cap,c,q,a,b,w,w,out)||out.value!=3)return false;
 auto bad=w;bad.pair.current=5;
 if(execute(route,8,cap,c,q,a,b,bad,w,out)||out.value!=3)return false;
 auto forged=route;forged.engine=S::ENGINE::GPU;
 if(execute(forged,8,cap,c,q,a,b,w,w,out)||
 execute(route,4,cap,c,q,a,b,w,w,out))return false;
 auto wrong=b;wrong.value=2;
 if(execute(route,8,cap,c,q,a,wrong,w,w,out)||
 !c.transfer({1,PATH::SOUTH,PATH::NORTH,1,true,true}))return false;
 return !execute(route,8,cap,c,q,a,b,w,w,out)&&out.value==3;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
