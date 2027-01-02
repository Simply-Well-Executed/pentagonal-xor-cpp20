// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_PIKINGSTAR_R06.hpp"
#include "../../include/BOOLEANSTAR_SHA256.hpp"
namespace GLONASS::BIOFIZZ::PIKINGSTAR_R07 {
namespace P=PIKINGSTAR_R04;namespace A=P::A;namespace D=P::D;namespace H=::BOOLEANSTAR::SHA256;
using D::U;using D::Status;using H::Digest;using H::Byte;
constexpr bool same(const Digest& a,const Digest& b) noexcept {
 for(unsigned i=0;i<32;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;
}
constexpr bool nonzero(const Digest& a) noexcept {
 for(unsigned i=0;i<32;++i)if(a.bytes[i])return true;return false;
}
constexpr void put(Byte* p,U x) noexcept {
 for(unsigned i=0;i<8;++i)p[i]=static_cast<Byte>(x>>(8*i));
}
constexpr bool word(H::Stream& s,U x) noexcept {Byte b[8]{};put(b,x);return s.update(b,8);}
constexpr bool context(H::Stream& s,D::Context c) noexcept {
 return word(s,c.source)&&word(s,c.generation)&&word(s,c.ticket)&&
 word(s,static_cast<unsigned>(c.kind))&&word(s,static_cast<unsigned>(c.policy));
}
constexpr bool ratio(H::Stream& s,D::Ratio x) noexcept {
 return word(s,static_cast<U>(x.n))&&word(s,x.d);
}
// Canonical field order, no struct padding, all observed/requested bytes
// including failed routes. Caller must exclude sensitive payloads.
constexpr bool record(H::Stream& s,const P::Evidence& e) noexcept {
 return context(s,e.context)&&word(s,static_cast<unsigned>(e.op))&&ratio(s,e.lhs)&&ratio(s,e.rhs)&&
 ratio(s,e.candidate)&&ratio(s,e.reference)&&word(s,static_cast<unsigned>(e.requested.mode))&&word(s,e.requested.present)&&
 s.update(e.requested.frame.byte,55)&&s.update(e.observed.byte,55)&&s.update(e.recovered.byte,32)&&
 word(s,static_cast<unsigned>(e.reason))&&context(s,e.route.context)&&word(s,static_cast<unsigned>(e.route.route))&&
 word(s,static_cast<unsigned>(e.route.reason))&&word(s,e.route.label)&&word(s,static_cast<unsigned>(e.codec))&&
 word(s,static_cast<unsigned>(e.stop))&&word(s,static_cast<unsigned>(e.execution))&&word(s,static_cast<unsigned>(e.oracle))&&
 word(s,static_cast<unsigned>(e.decision))&&word(s,e.crown_attempted?1:0)&&word(s,e.header_match?1:0)&&
 word(s,e.wide_attempted?1:0)&&word(s,e.published?1:0);
}
constexpr bool prefix(const P::Journal& j,A::Scope scope,unsigned count,Digest& out) noexcept {
 if(!A::valid(scope)||count>scope.quota||count>j.size()||!j.audit())return false;
 H::Stream s{};
 if(!word(s,0x50534b4a00000001ULL)||!word(s,scope.source)||!word(s,scope.generation)||
 !word(s,scope.first_ticket)||!word(s,scope.quota)||!word(s,count))return false;
 for(unsigned i=0;i<count;++i){
  P::Evidence e{};
  if(!j.read(i,e)||e.context.source!=scope.source||e.context.generation!=scope.generation||
   e.context.ticket!=scope.first_ticket+i||!record(s,e))return false;
 }
 return s.finish(out);
}
struct Manifest {
 A::Scope scope{};U sequence{},utc_seconds{};unsigned count{};
 Digest journal{},source{},build{},previous{};
};
// UTC seconds since Unix epoch, supplied by trusted external clock;
// serialized offset is explicitly zero. Not an observed timestamp here.
inline constexpr unsigned intent_size=208,wire_size=intent_size+32;
struct Wire {Byte byte[wire_size]{};};
constexpr bool valid(const Manifest& m) noexcept {
 return A::valid(m.scope)&&m.sequence&&m.utc_seconds&&m.count&&m.count<=m.scope.quota&&
 nonzero(m.journal)&&nonzero(m.source)&&nonzero(m.build)&&
 (m.sequence==1?!nonzero(m.previous):nonzero(m.previous));
}
constexpr bool encode(const Manifest& m,Wire& out,Digest& root) noexcept {
 if(!valid(m))return false;
 Wire w{};const U fields[]={0x50534b4300000001ULL,1,m.scope.source,m.scope.generation,m.scope.first_ticket,
 m.scope.quota,m.count,m.sequence,m.utc_seconds,0};
 for(unsigned i=0;i<10;++i)put(w.byte+i*8,fields[i]);
 const Digest d[]={m.journal,m.source,m.build,m.previous};
 for(unsigned k=0;k<4;++k)for(unsigned i=0;i<32;++i)w.byte[80+k*32+i]=d[k].bytes[i];
 H::Stream h{};Digest r{};if(!h.update(w.byte,intent_size)||!h.finish(r))return false;
 for(unsigned i=0;i<32;++i)w.byte[intent_size+i]=r.bytes[i];
 out=w;root=r;return true;
}
constexpr bool same_scope(A::Scope a,A::Scope b) noexcept {
 return a.source==b.source&&a.generation==b.generation&&a.first_ticket==b.first_ticket&&a.quota==b.quota;
}
// Require externally trusted previous root; verify exact retained prefix.
constexpr Status prepare(const P::Journal& j,A::Scope scope,U sequence,U utc,const Digest& source,const Digest& build,
 const Manifest* prior,const Digest& trusted_prior,Manifest& out) noexcept {
 Manifest m{};m.scope=scope;m.sequence=sequence;m.utc_seconds=utc;m.count=j.size();m.source=source;m.build=build;
 if(prior){
  Wire w{};Digest root{},old{};
  if(!encode(*prior,w,root)||!nonzero(trusted_prior)||!same(root,trusted_prior)||
   !same_scope(scope,prior->scope)||prior->sequence==~0ULL||sequence!=prior->sequence+1||
   utc<prior->utc_seconds||m.count<=prior->count||!same(source,prior->source)||!same(build,prior->build))
   return Status::REJECTED;
  if(!prefix(j,scope,prior->count,old)||!same(old,prior->journal))return Status::REJECTED;
  m.previous=root;
 }else if(sequence!=1||nonzero(trusted_prior))return Status::REJECTED;
 if(!prefix(j,scope,m.count,m.journal)||!valid(m))return Status::REJECTED;
 out=m;return Status::PASS;
}
enum class Scan:unsigned { REJECTED, PARTIAL, MATCHED };
constexpr Scan scan(const Byte* bytes,unsigned n,const Manifest& expected,const Digest& trusted_root) noexcept {
 Wire w{};Digest root{};
 if((!bytes&&n)||n>wire_size||!encode(expected,w,root)||!nonzero(trusted_root)||!same(root,trusted_root))
  return Scan::REJECTED;
 for(unsigned i=0;i<n;++i)if(bytes[i]!=w.byte[i])return Scan::REJECTED;
 return n==wire_size?Scan::MATCHED:Scan::PARTIAL;
}
// Restart eligibility is not automatic continuation. Full retained journal
// must be supplied, checked and anchored before a next-ticket hint.
struct Resume {U next_ticket{};unsigned remaining{};bool exhausted{};};
constexpr Status resume(const P::Journal& j,const Manifest& m,const Byte* bytes,unsigned n,
 const Digest& trusted_root,Resume& out) noexcept {
 const auto s=scan(bytes,n,m,trusted_root);
 if(s!=Scan::MATCHED)return s==Scan::PARTIAL?Status::HOLD:Status::REJECTED;
 Digest d{};
 if(j.size()!=m.count||!prefix(j,m.scope,m.count,d)||!same(d,m.journal))return Status::REJECTED;
 Resume r{};r.remaining=m.scope.quota-m.count;r.exhausted=!r.remaining;
 if(!r.exhausted)r.next_ticket=m.scope.first_ticket+m.count;
 out=r;return Status::PASS;
}
inline constexpr bool DURABILITY_QUALIFIED=false,RELEASE_HOLD=true;
}
