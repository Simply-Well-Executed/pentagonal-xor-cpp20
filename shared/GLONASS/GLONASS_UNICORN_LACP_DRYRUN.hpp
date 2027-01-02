// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::UNICORN::LACP_DRYRUN {
using U=unsigned long long;
inline constexpr unsigned SIZE=110;
inline constexpr U FAST=1000,SLOW=30000,SHORT=3000,LONG=90000;
// Restricted canonical v1 payload profile, starting at Slow Protocol subtype.
// IEEE P802.1AX-Rev/D1.0 (2018), 6.4.2.3 and receive machine;
// public draft reference, not final standard certification.
// Reserved/pad zero is a stricter local fixture rule, not general RX behavior.
struct PORT {unsigned priority{};unsigned char system[6]{};unsigned key{},port_priority{},port{},state{};};
struct PDU {PORT actor{},partner{};unsigned collector_delay{};};
constexpr unsigned be(const unsigned char* p) noexcept {return unsigned(p[0])*256+p[1];}
constexpr PORT read(const unsigned char* p) noexcept {
 PORT r{};r.priority=be(p);for(unsigned i=0;i<6;++i)r.system[i]=p[2+i];
 r.key=be(p+8);r.port_priority=be(p+10);r.port=be(p+12);r.state=p[14];return r;
}
constexpr bool zeros(const unsigned char* p,unsigned n) noexcept {
 for(unsigned i=0;i<n;++i)if(p[i])return false;return true;
}
constexpr bool parse(const unsigned char* p,unsigned n,PDU& out) noexcept {
 if(!p||n!=SIZE||p[0]!=1||p[1]!=1||p[2]!=1||p[3]!=20||
 p[22]!=2||p[23]!=20||p[42]!=3||p[43]!=16||p[58]||p[59]||
 !zeros(p+19,3)||!zeros(p+39,3)||!zeros(p+46,12)||!zeros(p+60,50))return false;
 PDU v{read(p+4),read(p+24),be(p+44)};out=v;return true;
}
struct CLOCK {bool observed{};U last_ms{},now_ms{};};
enum class STATE:unsigned {UNKNOWN,CURRENT,EXPIRED};
struct REPORT {STATE state{};U receive_timeout_ms{},peer_requested_period_ms{};bool periodic{};};
constexpr bool inspect(const PDU& p,unsigned local_state,CLOCK c,REPORT& out) noexcept {
 if(local_state>255||p.actor.state>255||(c.observed&&c.now_ms<c.last_ms))return false;
 // Local timeout preference controls local receive timer. Remote actor
 // preference controls our prospective periodic TX cadence, not vice versa.
 REPORT r{};r.receive_timeout_ms=(local_state&2)?SHORT:LONG;
 r.peer_requested_period_ms=(p.actor.state&2)?FAST:SLOW;
 r.periodic=((local_state|p.actor.state)&1)!=0;
 if(c.observed)r.state=c.now_ms-c.last_ms>=r.receive_timeout_ms?STATE::EXPIRED:STATE::CURRENT;
 out=r;return true;
}
constexpr bool regression() noexcept {
 unsigned char p[SIZE]{};p[0]=p[1]=p[2]=1;p[3]=20;p[22]=2;p[23]=20;p[42]=3;p[43]=16;
 p[4]=0x12;p[5]=0x34;p[18]=3;p[38]=1;p[44]=1;p[45]=2;
 PDU d{};REPORT r{};
 if(!parse(p,SIZE,d)||d.actor.priority!=0x1234||d.actor.state!=3||d.collector_delay!=258)return false;
 for(unsigned n=0;n<SIZE;++n)if(parse(p,n,d))return false;
 if(parse(nullptr,SIZE,d)||parse(p,SIZE+1,d))return false;
 p[23]=19;if(parse(p,SIZE,d)||d.actor.priority!=0x1234)return false;p[23]=20;
 p[60]=1;if(parse(p,SIZE,d))return false;p[60]=0;
 if(!inspect(d,0,{false,0,0},r)||r.state!=STATE::UNKNOWN||!r.periodic||
 r.receive_timeout_ms!=LONG||r.peer_requested_period_ms!=FAST)return false;
 if(!inspect(d,2,{true,100,3099},r)||r.state!=STATE::CURRENT||
 !inspect(d,2,{true,100,3100},r)||r.state!=STATE::EXPIRED||
 inspect(d,2,{true,100,99},r)||r.state!=STATE::EXPIRED)return false;
 if(!inspect(d,0,{true,0,89999},r)||r.state!=STATE::CURRENT||
 !inspect(d,0,{true,0,90000},r)||r.state!=STATE::EXPIRED)return false;
 d.actor.state=0;return inspect(d,0,{true,~U{0}-1,~U{0}},r)&&
 !r.periodic&&r.peer_requested_period_ms==SLOW&&r.state==STATE::CURRENT;
}
static_assert(regression());
inline constexpr bool LIVE_TX=false,LIVE_RX=false,CONFORMANCE=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
