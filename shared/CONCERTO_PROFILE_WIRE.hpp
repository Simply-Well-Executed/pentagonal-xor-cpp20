// SPDX-License-Identifier: 0BSD
#pragma once
#include "CONCERTO_TEMPORAL_WIRE.hpp"
#include "CALANDER_TIMECULTURA.hpp"
namespace GLONASS::CONCERTO::PROFILE_WIRE {
namespace W=TEMPORAL_WIRE;
namespace X=TEMPORAL;
namespace A=::GLONASS::CALANDER;
namespace M=A::ACTIVITY;
namespace Y=M::Y;
namespace H=W::H;
using Byte=W::Byte;
using STATUS=X::STATUS;
enum class KIND:U { ACTIVITY=1,TRAVEL=2 };
inline constexpr U SCHEMA=0x435450524f460001ULL,HEADER=32,META=128,
 BODY=HEADER+W::SIZE,DATA=BODY+META,RATIONAL_BYTES=64;
template<unsigned F>struct FRAME {
 static_assert(F==1||F==5);
 static constexpr U SIZE=DATA+U(F)*Y::SLOTS*RATIONAL_BYTES;
 Byte bytes[SIZE]{};
};
using ACTIVITY_FRAME=FRAME<5>;
using TRAVEL_FRAME=FRAME<1>;
static_assert(ACTIVITY_FRAME::SIZE==92480&&TRAVEL_FRAME::SIZE==18752);
using Q=R::RATIONAL<8>;
// Fixed 256-bit numerator and denominator; finite nonnegative reduced values.
// No padding or implicit rounding. Every 64-bit pair of limbs is interleaved.
constexpr bool put_q(Byte* p,const Q& q) noexcept {
 if(!RATIONAL_PHASE::canonical(q))return false;
 for(unsigned i=0;i<4;++i){
  if(!W::put_word(p+8*i,U(q.numerator.limb[2*i])|(U(q.numerator.limb[2*i+1])<<32))||
   !W::put_word(p+32+8*i,U(q.denominator.limb[2*i])|(U(q.denominator.limb[2*i+1])<<32)))return false;
 }
 return true;
}
constexpr bool get_q(const Byte* p,Q& out) noexcept {
 Q q{};
 for(unsigned i=0;i<4;++i){
  U n=0,d=0;if(!W::get_word(p+8*i,n)||!W::get_word(p+32+8*i,d))return false;
  q.numerator.limb[2*i]=R::W(n);q.numerator.limb[2*i+1]=R::W(n>>32);
  q.denominator.limb[2*i]=R::W(d);q.denominator.limb[2*i+1]=R::W(d>>32);
 }
 if(!RATIONAL_PHASE::canonical(q))return false;out=q;return true;
}
template<unsigned F>constexpr bool digest(const FRAME<F>& f,H::Digest& out) noexcept {
 return W::B::digest(f.bytes,FRAME<F>::SIZE,out);
}
template<unsigned F>constexpr STATUS start(const X::RECORD& day,W::LINK link,
 KIND kind,const U(&meta)[16],FRAME<F>& f) noexcept {
 W::FRAME t{};auto s=W::encode(day,link,t);if(s!=STATUS::EXACT)return s;
 W::B::put(f.bytes,SCHEMA);W::B::put(f.bytes+8,U(kind));
 W::B::put(f.bytes+16,W::SIZE);W::B::put(f.bytes+24,FRAME<F>::SIZE-DATA+META);
 for(U i=0;i<W::SIZE;++i)f.bytes[HEADER+i]=t.bytes[i];
 for(unsigned i=0;i<16;++i)if(!W::put_word(f.bytes+BODY+8*i,meta[i]))return STATUS::REJECTED;
 if(!W::B::Z::fold(f.bytes+BODY,META,false))return STATUS::REJECTED;
 return STATUS::EXACT;
}
template<unsigned F>constexpr STATUS open(const Byte* bytes,U size,W::LINK link,KIND kind,
 const H::Digest* expected,X::RECORD& day,U(&meta)[16]) noexcept {
 if(!bytes||size!=FRAME<F>::SIZE||!W::valid(link)||W::B::get(bytes)!=SCHEMA||
 W::B::get(bytes+8)!=U(kind)||W::B::get(bytes+16)!=W::SIZE||
 W::B::get(bytes+24)!=size-DATA+META)return STATUS::REJECTED;
 if(!expected)return STATUS::HOLD;
 H::Digest observed{},inner{};
 if(!W::B::digest(bytes,size,observed)||!H::equal(observed,*expected)||
 !W::B::digest(bytes+HEADER,W::SIZE,inner))return STATUS::REJECTED;
 X::RECORD r{};auto s=W::decode(bytes+HEADER,W::SIZE,link,&inner,r);if(s!=STATUS::EXACT)return s;
 if(X::assess(r)!=STATUS::EXACT)return STATUS::REJECTED;
 Byte m[META]{};for(U i=0;i<META;++i)m[i]=bytes[BODY+i];
 if(!W::B::Z::fold(m,META,true))return STATUS::REJECTED;
 U words[16]{};for(unsigned i=0;i<16;++i)if(!W::get_word(m+8*i,words[i]))return STATUS::REJECTED;
 for(unsigned i=0;i<16;++i)meta[i]=words[i];day=r;return STATUS::EXACT;
}
template<class V>constexpr STATUS encode(const M::PROFILE<8>& p,A::CONFIG config,
 W::LINK link,const V& verifier,ACTIVITY_FRAME& out) noexcept {
 M::REPORT<8> report{};auto s=M::inspect(p,config,verifier,report);if(s!=STATUS::EXACT)return s;
 const auto c=p.context;
 const U meta[16]={c.subject,c.source,c.revision,c.authorization,U(c.purpose),
 config.source,config.revision,config.protocol,config.yurgul_span,Y::SLOTS,5};
 ACTIVITY_FRAME f{};s=start(c.day,link,KIND::ACTIVITY,meta,f);if(s!=STATUS::EXACT)return s;
 for(unsigned i=0;i<Y::SLOTS;++i)for(unsigned j=0;j<5;++j)
  if(!put_q(f.bytes+DATA+(U(i)*5+j)*RATIONAL_BYTES,p.hours[i][j]))return STATUS::REJECTED;
 out=f;return STATUS::EXACT;
}
struct ACTIVITY_CONTENT {M::PROFILE<8> profile{};A::CONFIG config{};};
template<class V>constexpr STATUS decode(const Byte* bytes,U size,W::LINK link,
 const H::Digest* expected,const V& verifier,ACTIVITY_CONTENT& out) noexcept {
 ACTIVITY_CONTENT c{};U m[16]{};
 auto s=open<5>(bytes,size,link,KIND::ACTIVITY,expected,c.profile.context.day,m);if(s!=STATUS::EXACT)return s;
 if(m[9]!=Y::SLOTS||m[10]!=5)return STATUS::REJECTED;
 for(unsigned i=11;i<16;++i)if(m[i])return STATUS::REJECTED;
 auto& p=c.profile;p.context.subject=m[0];p.context.source=m[1];p.context.revision=m[2];
 p.context.authorization=m[3];p.context.purpose=M::PURPOSE(m[4]);
 c.config={m[5],m[6],m[7],m[8]};
 for(unsigned i=0;i<Y::SLOTS;++i)for(unsigned j=0;j<5;++j)
  if(!get_q(bytes+DATA+(U(i)*5+j)*RATIONAL_BYTES,p.hours[i][j]))return STATUS::REJECTED;
 M::REPORT<8> report{};s=M::inspect(p,c.config,verifier,report);if(s!=STATUS::EXACT)return s;
 out=c;return STATUS::EXACT;
}
template<class V>constexpr STATUS encode(const X::RECORD& day,const Y::PROFILE<8>& p,
 W::LINK link,const V& verifier,TRAVEL_FRAME& out) noexcept {
 if(p.scope.origin!=day.basis.origin||p.scope.protocol!=day.basis.protocol)return STATUS::INCOMPARABLE;
 Y::DEMAND<8> demand{};
 auto s=M::travel(day,&p,1,p.scope,verifier,demand);if(s!=STATUS::EXACT)return s;
 const U meta[16]={p.scope.station,p.scope.direction,p.scope.protocol,p.scope.origin,
 p.subject,p.source,p.revision,p.authorization,p.phase,Y::SLOTS,1};
 TRAVEL_FRAME f{};s=start(day,link,KIND::TRAVEL,meta,f);if(s!=STATUS::EXACT)return s;
 for(unsigned i=0;i<Y::SLOTS;++i)
  if(!put_q(f.bytes+DATA+U(i)*RATIONAL_BYTES,p.arrivals[i]))return STATUS::REJECTED;
 out=f;return STATUS::EXACT;
}
struct TRAVEL_CONTENT {X::RECORD day{};Y::PROFILE<8> profile{};};
template<class V>constexpr STATUS decode(const Byte* bytes,U size,W::LINK link,
 const H::Digest* expected,const V& verifier,TRAVEL_CONTENT& out) noexcept {
 TRAVEL_CONTENT c{};U m[16]{};
 auto s=open<1>(bytes,size,link,KIND::TRAVEL,expected,c.day,m);if(s!=STATUS::EXACT)return s;
 if(m[8]>=Y::SLOTS||m[9]!=Y::SLOTS||m[10]!=1)return STATUS::REJECTED;
 for(unsigned i=11;i<16;++i)if(m[i])return STATUS::REJECTED;
 auto& p=c.profile;p.scope={m[0],m[1],m[2],m[3]};
 p.subject=m[4];p.source=m[5];p.revision=m[6];p.authorization=m[7];p.phase=unsigned(m[8]);
 if(p.scope.origin!=c.day.basis.origin||p.scope.protocol!=c.day.basis.protocol)return STATUS::INCOMPARABLE;
 for(unsigned i=0;i<Y::SLOTS;++i)
  if(!get_q(bytes+DATA+U(i)*RATIONAL_BYTES,p.arrivals[i]))return STATUS::REJECTED;
 Y::DEMAND<8> demand{};s=M::travel(c.day,&p,1,p.scope,verifier,demand);if(s!=STATUS::EXACT)return s;
 out=c;return STATUS::EXACT;
}
// Counts describe one profile per member. No double counting embedded time.
constexpr bool account(KIND kind,U members,U payload,W::ACCOUNT& out) noexcept {
 const U size=kind==KIND::ACTIVITY?ACTIVITY_FRAME::SIZE:
 kind==KIND::TRAVEL?TRAVEL_FRAME::SIZE:0;
 if(!size||!W::K::valid(members)||members>~U(0)/size)return false;
 const U extra=members*size;if(payload>~U(0)-extra)return false;
 W::A::BYTES total{};if(!W::A::archive(members,{payload+extra},total))return false;
 out={members,extra,payload+extra,total.value};return true;
}
inline constexpr bool DURABLE=false,COMPULSORY_SCHEDULING=false,RELEASE_HOLD=true;
}
