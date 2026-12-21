// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_HAODA_INTEGRATION.hpp"
namespace GLONASS::UNICORN::TEMBER {
using U=unsigned long long;
namespace A=HAODA_INTEGRATION;
inline constexpr unsigned GRID=300,GON=64,RADIAN_BUDGET=128;
inline constexpr U LOCAL_TARGET_NS=10000000ULL;
enum class SPOT {LOCAL,SYN,ACK,SYN_ACK};
constexpr SPOT spot(U beat) noexcept {
 switch(beat%GRID){case 39:return SPOT::SYN;case 78:return SPOT::ACK;
 case 156:return SPOT::SYN_ACK;default:return SPOT::LOCAL;}
}
// Cadence is repeated per 300 logical beats; not TCP handshake semantics.
// Shared revision only commits after every configured participant attests
// to the same independently established canonical revision.
class SYNCHRONIZATION {
 U epoch_{},revision_{},required_{},ack_{},committed_{};
 SPOT phase_{SPOT::LOCAL};bool begun_{};
public:
 constexpr bool begin(U beat,U revision,U participants) noexcept {
  if(spot(beat)!=SPOT::SYN||!revision||!participants||revision<=committed_||
     (begun_&&beat/GRID<=epoch_))return false;
  epoch_=beat/GRID;revision_=revision;required_=participants;ack_=0;
  phase_=SPOT::SYN;begun_=true;return true;
 }
 constexpr bool acknowledge(U beat,unsigned peer,U revision,bool independently_verified) noexcept {
  if(!begun_||beat/GRID!=epoch_||spot(beat)!=SPOT::ACK||
     (phase_!=SPOT::SYN&&phase_!=SPOT::ACK)||peer>=GON||
     revision!=revision_||!independently_verified)return false;
  U bit=U{1}<<peer;
  if(!(required_&bit)||(ack_&bit))return false;
  ack_|=bit;phase_=SPOT::ACK;return true;
 }
 constexpr bool commit(U beat,U& out) noexcept {
  if(!begun_||phase_!=SPOT::ACK||beat/GRID!=epoch_||
     spot(beat)!=SPOT::SYN_ACK||ack_!=required_)return false;
  committed_=revision_;phase_=SPOT::SYN_ACK;out=committed_;return true;
 }
 constexpr U shared_revision() const noexcept{return committed_;}
};
// LAN is an environment, not a genre. Profiles are proposed engineering
// targets, not measured latency or mandatory simulation rates.
enum class GAME {FPS,MOBA,MMORPG,OTHER};
enum class LINK {LAN,WAN};
struct PROFILE {unsigned updates_hz{},presentation_hz{};U jitter_budget_ns{},rtt_target_ns{};};
constexpr PROFILE profile(GAME g,LINK l) noexcept {
 U rtt=l==LINK::LAN?5000000ULL:80000000ULL;
 switch(g){
 case GAME::FPS:return {100,60,10000000ULL,l==LINK::LAN?rtt:40000000ULL};
 case GAME::MOBA:return {30,60,20000000ULL,rtt};
 case GAME::MMORPG:return {20,60,50000000ULL,l==LINK::LAN?rtt:150000000ULL};
 case GAME::OTHER:return {30,60,20000000ULL,rtt};
 }
 return {};
}
// Absolute inter-packet spacing variation in ns, not RTT or one-way delay.
// Monotonic sender and receiver clocks with equivalent rate required.
// Reject reordered samples here; count loss/reordering separately upstream.
// No RFC3550 estimator claim (this records exact raw variation and peak).
class CRITTER {
 U send_{},recv_{},peak_{},last_{};bool initialized_{};
public:
 constexpr bool observe(U send,U recv) noexcept {
  if(!initialized_){send_=send;recv_=recv;initialized_=true;return true;}
  if(send<=send_||recv<recv_)return false;
  U a=send-send_,b=recv-recv_;
  last_=a>b?a-b:b-a;if(last_>peak_)peak_=last_;
  send_=send;recv_=recv;return true;
 }
 constexpr U last() const noexcept{return last_;}
 constexpr U peak() const noexcept{return peak_;}
 constexpr bool within(PROFILE p) const noexcept{return initialized_&&peak_<=p.jitter_budget_ns;}
};
// HAODA loopback admission: exact reconstructed page, modeled envelope
// bytes plus declared overhead, shared OC7 credit. No external wire claim.
// Jitter excursion blocks this presentation candidate, never erases source.
constexpr bool admit(const CRITTER& jitter,PROFILE p,const A::BUNDLE& b,
 const A::T::RECORD& expected,A::H::ID base_id,const A::H::PAGE& baseline,
 const A::H::PAGE& trusted,U overhead,OC7::CREDIT& credit,A::H::PAGE& out) noexcept {
 return jitter.within(p)&&A::receive(b,expected,base_id,baseline,trusted,overhead,credit,out);
}
constexpr bool regression() noexcept {
 SYNCHRONIZATION s;U shared=0;
 if(!s.begin(39,1,3)||!s.acknowledge(78,0,1,true)||s.commit(156,shared)||
 s.acknowledge(78,0,1,true)||!s.acknowledge(78,1,1,true)||
 !s.commit(156,shared)||shared!=1||s.commit(156,shared)||s.begin(39,2,3))return false;
 if(!s.begin(339,2,1)||s.acknowledge(378,0,2,false)||s.shared_revision()!=1)return false;
 CRITTER j;if(!j.observe(0,0)||!j.observe(10000000,12000000)||
 j.last()!=2000000||!j.observe(20000000,35000000)||j.peak()!=13000000||
 j.within(profile(GAME::FPS,LINK::LAN))||!j.within(profile(GAME::MOBA,LINK::WAN)))return false;
 for(unsigned g=0;g<4;++g)for(unsigned l=0;l<2;++l){
  auto p=profile(static_cast<GAME>(g),static_cast<LINK>(l));
  if(!p.updates_hz||GRID%p.updates_hz||GRID%p.presentation_hz)return false;
 }
 return !j.observe(19000000,36000000)&&spot(300)==SPOT::LOCAL;
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,NETWORK_MEASURED=false,RELEASE_HOLD=true;
}
