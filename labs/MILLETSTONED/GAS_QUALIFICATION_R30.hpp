// SPDX-License-Identifier: 0BSD
#pragma once
#include "GAS_PROPAGATION_CUSTODY_R30.hpp"
namespace milletstoned::lot41::qualification {
namespace P=lot41::custody;namespace C=lot32::custody;namespace M=lot18;
using C::Digest;
struct Commit {M::B bytes[20]{};};
enum class Test:U {model=1,custody=2,auxiliary=3,filesystem=4};
// Exact existing R30 denominator; supplemental gate fixture is not a fifth
// original acceptance test. Each digest refers to externally retained bytes.
inline constexpr const char* TEST_NAMES[]={
 "milletstoned_silverhand_r30","milletstoned_silverhand_custody_r30",
 "milletstoned_silverhand_aux_custody_r30","milletstoned_silverhand_filesystem_r30"};
struct TestReceipt {Test id{};U exit_code{};bool executed{};Digest executable{},log{};};
struct Run {
 Commit head{};U msvc_version{},cmake_major{},cmake_minor{},cmake_patch{};
 bool native_windows_msvc{},clean_source{};
 Digest source_manifest{},toolchain{},build_log{},ctest_log{};
 TestReceipt tests[4]{};
};
constexpr bool same_commit(const Commit& a,const Commit& b) noexcept {
 unsigned diff=0,nz=0;for(unsigned i=0;i<20;++i){diff|=a.bytes[i]^b.bytes[i];nz|=a.bytes[i];}return nz&&!diff;
}
inline constexpr unsigned BODY=8+20+6*8+4*32+4*(3*8+2*32);
constexpr bool manifest(const Run& r,Digest& out){
 if(!same_commit(r.head,r.head)||!r.msvc_version||r.cmake_major!=3||r.cmake_minor!=30||r.cmake_patch||
 !r.native_windows_msvc||!r.clean_source||!M::nonzero(r.source_manifest)||!M::nonzero(r.toolchain)||
 !M::nonzero(r.build_log)||!M::nonzero(r.ctest_log))return false;
 M::B bytes[BODY]{};unsigned off=0;
 auto word=[&](U v){M::put(bytes+off,v);off+=8;};
 auto digest=[&](const Digest& d){for(unsigned i=0;i<32;++i)bytes[off++]=d.bytes[i];};
 word(0x4741535155413031ULL);
 for(auto b:r.head.bytes)bytes[off++]=b;
 word(r.msvc_version);word(r.cmake_major);word(r.cmake_minor);word(r.cmake_patch);word(r.native_windows_msvc);word(r.clean_source);
 digest(r.source_manifest);digest(r.toolchain);digest(r.build_log);digest(r.ctest_log);
 for(unsigned i=0;i<4;++i){const auto& t=r.tests[i];
  if(t.id!=static_cast<Test>(i+1)||!t.executed||t.exit_code||!M::nonzero(t.executable)||!M::nonzero(t.log))return false;
  word(static_cast<U>(t.id));word(t.exit_code);word(t.executed);digest(t.executable);digest(t.log);
 }
 return off==BODY&&C::dual(bytes,BODY,out);
}
// Authentication must check actual immutable source, toolchain and all four
// native execution receipts. Nonzero digests, flags and synthetic fixture
// objects do not themselves prove tests ran or authorize LOT42.
using Authenticate=bool (*)(const Run&,const Digest&,void*) noexcept;
inline bool bound(const Run& r,const Commit& expected_head,const Digest& expected_manifest,
 const P::Wire& gas,Authenticate authenticate,void* context) noexcept {
 Digest d{};P::Record record{};
 return authenticate&&same_commit(r.head,expected_head)&&manifest(r,d)&&M::H::equal(d,expected_manifest)&&
 P::decode(gas,record)&&M::H::equal(record.tests,d)&&authenticate(r,d,context);
}
inline constexpr bool LOT42_AUTHORIZED=false;
inline constexpr bool RELEASE_HOLD=true;
}
