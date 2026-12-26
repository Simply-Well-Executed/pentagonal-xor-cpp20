// SPDX-License-Identifier: 0BSD
#pragma once
#include "GAS_QUALIFICATION_R30.hpp"
namespace milletstoned::lot41::qualification::v02 {
// Additive qualification profile. V01 digest/wire/entry points unchanged.
// UTC POSIX-epoch milliseconds as a numeric convention only; no POSIX API.
// Range 1970-01-01T00:00:00.001+00:00 through year 9999 inclusive.
inline constexpr U MAX_UTC_MS=253402300799999ULL;
struct Interval {U start{},end{};};
constexpr bool valid(Interval x) noexcept {
 return x.start&&x.start<=x.end&&x.end<=MAX_UTC_MS;
}
struct Receipt {Interval time{};U selected{},passed{};Digest junit{};};
struct Evidence {
 Run original{};
 U ps_major{},ps_minor{},ps_patch{};
 Digest sdk_manifest{},powershell_binary{},configure_log{};
 U configure_exit{},build_exit{};
 Interval configure{},build{};
 Receipt tests[4]{};
};
// Domain-separated fixed canonical body, no native struct padding.
inline constexpr unsigned BODY=8+32+3*8+3*32+2*8+4*8+4*(4*8+32);
static_assert(BODY==464);
constexpr bool manifest(const Evidence& e,Digest& out){
 Digest parent{};
 if(!qualification::manifest(e.original,parent)||
    e.ps_major!=7||e.ps_minor!=7||e.ps_patch||
    !M::nonzero(e.sdk_manifest)||!M::nonzero(e.powershell_binary)||
    !M::nonzero(e.configure_log)||e.configure_exit||e.build_exit||
    !valid(e.configure)||!valid(e.build)||e.configure.end>e.build.start)return false;
 U end=e.build.end;
 for(const auto& t:e.tests){
  if(!valid(t.time)||t.time.start<end||t.selected!=1||t.passed!=1||!M::nonzero(t.junit))return false;
  end=t.time.end;
 }
 M::B bytes[BODY]{};unsigned off=0;
 // V02 explicitly chooses big-endian words, independent of V01's opaque digest.
 auto word=[&](U v){for(unsigned i=0;i<8;++i)bytes[off++]=static_cast<M::B>(v>>(56-8*i));};
 auto digest=[&](const Digest& x){for(unsigned i=0;i<32;++i)bytes[off++]=x.bytes[i];};
 word(0x4741535155413032ULL);digest(parent);
 word(e.ps_major);word(e.ps_minor);word(e.ps_patch);
 digest(e.sdk_manifest);digest(e.powershell_binary);digest(e.configure_log);
 word(e.configure_exit);word(e.build_exit);
 word(e.configure.start);word(e.configure.end);word(e.build.start);word(e.build.end);
 for(const auto& t:e.tests){
  word(t.time.start);word(t.time.end);word(t.selected);word(t.passed);digest(t.junit);
 }
 Digest candidate{};
 if(off!=BODY||!C::dual(bytes,BODY,candidate))return false;
 out=candidate;return true;
}
// A new record may explicitly bind this V02 digest. A V01 gas record
// cannot be silently promoted or reinterpreted. The external verifier
// must authenticate the raw source, SDK, executable, logs, JUnit and
// timestamp evidence; field validity alone cannot establish execution.
using Authenticate=bool (*)(const Evidence&,const Digest&,void*) noexcept;
inline bool bound(const Evidence& e,const Commit& expected_head,const Digest& expected_manifest,
 const P::Wire& gas,Authenticate authenticate,void* context) noexcept {
 Digest d{};P::Record record{};
 return authenticate&&same_commit(e.original.head,expected_head)&&manifest(e,d)&&
 M::H::equal(d,expected_manifest)&&P::decode(gas,record)&&
 M::H::equal(record.tests,d)&&authenticate(e,d,context);
}
inline constexpr bool LOT42_AUTHORIZED=false,RELEASE_HOLD=true;
}
