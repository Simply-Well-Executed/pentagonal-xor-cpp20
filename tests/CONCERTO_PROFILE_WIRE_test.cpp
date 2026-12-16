// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_PROFILE_WIRE.hpp"
namespace C=GLONASS::CONCERTO;
namespace W=C::PROFILE_WIRE;
namespace M=W::M;
namespace X=C::TEMPORAL;
namespace R=C::R;
// Synthetic verifier only. Production verifier must bind every input field.
struct V {
 bool allow{};
 bool verify(const M::PROFILE<8>& p,W::A::CONFIG)const noexcept{return allow&&p.context.authorization==17;}
 bool verify(const X::RECORD&,const W::Y::PROFILE<8>& p)const noexcept{return allow&&p.authorization==18;}
};
int main(){
 X::RECORD day{{{1,2,3,4},5,6,X::ROLE::OBSERVATION},{7,8,9,X::SCALE::LOGICAL_ELAPSED},{86400,0},true};
 W::W::LINK link{10,11};W::H::Digest seal{};
 // Static test workspace prevents large simultaneous stack frames.
 static M::PROFILE<8> p{};static W::ACTIVITY_FRAME f{};static W::ACTIVITY_CONTENT out{};
 p.context={day,12,13,14,17,M::PURPOSE::OBSERVATION};
 W::A::CONFIG config{15,16,9,3};
 for(unsigned i=0;i<M::SLOTS;++i)if(R::make(false,1,12,p.hours[i][i%5])!=R::STATE::EXACT)return 1;
 if(W::encode(p,config,link,V{false},f)!=W::STATUS::HOLD)return 2;
 if(W::encode(p,config,link,V{true},f)!=W::STATUS::EXACT||!W::digest(f,seal))return 3;
 if(W::decode(f.bytes,W::ACTIVITY_FRAME::SIZE,link,nullptr,V{true},out)!=W::STATUS::HOLD||
 W::decode(f.bytes,W::ACTIVITY_FRAME::SIZE,link,&seal,V{false},out)!=W::STATUS::HOLD||
 out.profile.context.subject)return 4;
 if(W::decode(f.bytes,W::ACTIVITY_FRAME::SIZE,link,&seal,V{true},out)!=W::STATUS::EXACT||
 out.profile.context.subject!=12||out.config.yurgul_span!=3)return 5;
 f.bytes[W::DATA]^=1;
 if(W::decode(f.bytes,W::ACTIVITY_FRAME::SIZE,link,&seal,V{true},out)!=W::STATUS::REJECTED)return 6;
 f.bytes[W::DATA]^=1;
 // Re-sealed but noncanonical zero denominator in first slot.
 for(unsigned i=0;i<32;++i)f.bytes[W::DATA+32+i]=0;
 if(!W::digest(f,seal)||W::decode(f.bytes,W::ACTIVITY_FRAME::SIZE,link,&seal,V{true},out)!=W::STATUS::REJECTED)return 7;
 day.identity.role=X::ROLE::EVENT;
 static W::Y::PROFILE<8> travel{};static W::TRAVEL_FRAME tf{};static W::TRAVEL_CONTENT tc{};
 travel.scope={1,2,9,7};travel.subject=12;travel.source=13;travel.revision=14;travel.authorization=18;travel.phase=287;
 if(R::make(false,3,2,travel.arrivals[1])!=R::STATE::EXACT)return 8;
 if(W::encode(day,travel,link,V{true},tf)!=W::STATUS::EXACT||!W::digest(tf,seal))return 9;
 if(W::decode(tf.bytes,W::TRAVEL_FRAME::SIZE,link,&seal,V{true},tc)!=W::STATUS::EXACT||
 tc.profile.phase!=287||!X::same(tc.day.basis,day.basis))return 10;
 W::Y::DEMAND<8> demand{};int cmp=0;
 if(M::travel(tc.day,&tc.profile,1,tc.profile.scope,V{true},demand)!=W::STATUS::EXACT||
 !W::Y::T::compare(demand.slots[0],travel.arrivals[1],cmp)||cmp||
 !W::Y::T::compare(demand.total,travel.arrivals[1],cmp)||cmp)return 11;
 travel.scope.origin++;
 if(W::encode(day,travel,link,V{true},tf)!=W::STATUS::INCOMPARABLE)return 12;
 W::W::ACCOUNT account{};
 if(!W::account(W::KIND::ACTIVITY,1,0,account)||account.archive_bytes!=92984||
 !W::account(W::KIND::TRAVEL,4096,0,account)||account.sidecar_bytes!=76808192)return 13;
 if(W::account(W::KIND::TRAVEL,4097,0,account)||W::account(W::KIND::TRAVEL,1,~C::U(0),account))return 14;
 return W::RELEASE_HOLD&&!W::DURABLE&&!W::COMPULSORY_SCHEDULING?0:15;
}
