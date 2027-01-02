/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// P2: structured evidence admission, not a binary parser, compiler or attestation.
namespace GLONASS::BIOFIZZ::FLEC_R07::NATIVE {
using U=unsigned long long;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
struct DIGEST {unsigned char byte[32]{};};
constexpr bool present(const DIGEST& h) noexcept {
 for(unsigned i=0;i<32;++i)if(h.byte[i])return true;
 return false;
}
constexpr bool same(const DIGEST& a,const DIGEST& b) noexcept {
 for(unsigned i=0;i<32;++i)if(a.byte[i]!=b.byte[i])return false;
 return true;
}
struct VERSION {unsigned major{},minor{},patch{};};
constexpr bool same(VERSION a,VERSION b) noexcept {return a.major==b.major&&a.minor==b.minor&&a.patch==b.patch;}
enum class RESULT:unsigned {NOT_TESTED,RECORDED_SUCCESS,RECORDED_FAILURE};
enum class REVIEW:unsigned {UNREVIEWED,CLEAN,VIOLATION};
struct RECEIPT {
 U run{},module{},reviewer{},start_utc_second{},end_utc_second{};
 DIGEST source_manifest{},binary{},toolchain_log{},build_log{},test_log{},import_log{},dependency_log{};
 VERSION cmake{},ctest{},powershell{};
 bool windows{},msvc{},cpp20{},offline{},x64{};
 RESULT build{},test{};
 REVIEW cre{},crt{},std_dependency{},posix{},network{},transitive{},static_link{};
 unsigned authored{},executed{},passed{};
};
enum :unsigned {MISSING=1,WRONG_PROFILE=2,BUILD_FAILED=4,TEST_FAILED=8,DEPENDENCY_VIOLATION=16,
 UNREVIEWED=32,IDENTITY_MISMATCH=64,COUNT_MISMATCH=128};
struct ASSESSMENT {unsigned flags{};bool structurally_complete{};};
constexpr bool assess(const RECEIPT& r,U module,const DIGEST& source,unsigned expected,ASSESSMENT& out) noexcept {
 if(!module||!expected||!present(source)||unsigned(r.build)>2||unsigned(r.test)>2)return false;
 const REVIEW review[]={r.cre,r.crt,r.std_dependency,r.posix,r.network,r.transitive,r.static_link};
 for(auto x:review)if(unsigned(x)>2)return false;
 unsigned flags=0;
 if(!r.run||!r.reviewer||!r.start_utc_second||r.end_utc_second<r.start_utc_second||
 !present(r.source_manifest)||!present(r.binary)||!present(r.toolchain_log)||!present(r.build_log)||
 !present(r.test_log)||!present(r.import_log)||!present(r.dependency_log))flags|=MISSING;
 if(r.module!=module||!same(r.source_manifest,source))flags|=IDENTITY_MISMATCH;
 if(!same(r.cmake,{3,30,0})||!same(r.ctest,{3,30,0})||!same(r.powershell,{7,7,0})||
 !r.windows||!r.msvc||!r.cpp20||!r.offline||!r.x64)flags|=WRONG_PROFILE;
 if(r.build==RESULT::NOT_TESTED||r.test==RESULT::NOT_TESTED)flags|=MISSING;
 if(r.build==RESULT::RECORDED_FAILURE)flags|=BUILD_FAILED;
 if(r.test==RESULT::RECORDED_FAILURE)flags|=TEST_FAILED;
 if(r.authored!=expected||r.executed!=expected||r.passed!=r.executed)flags|=COUNT_MISMATCH;
 for(auto x:review){if(x==REVIEW::VIOLATION)flags|=DEPENDENCY_VIOLATION;else if(x==REVIEW::UNREVIEWED)flags|=UNREVIEWED;}
 out={flags,flags==0};return true;
}
// All synthetic identifiers below are fixtures, never execution receipts.
constexpr bool fixture() noexcept {
 DIGEST h{};h.byte[0]=1;ASSESSMENT a{};RECEIPT r{};
 if(!assess(r,1,h,1,a)||a.structurally_complete||!(a.flags&MISSING))return false;
 r.run=1;r.module=1;r.reviewer=2;r.start_utc_second=1;r.end_utc_second=2;
 r.source_manifest=h;r.binary=h;r.toolchain_log=h;r.build_log=h;r.test_log=h;r.import_log=h;r.dependency_log=h;
 r.cmake={3,30,0};r.ctest={3,30,0};r.powershell={7,7,0};
 r.windows=r.msvc=r.cpp20=r.offline=r.x64=true;
 r.build=r.test=RESULT::RECORDED_SUCCESS;r.authored=r.executed=r.passed=1;
 r.cre=r.crt=r.std_dependency=r.posix=r.network=r.transitive=r.static_link=REVIEW::CLEAN;
 if(!assess(r,1,h,1,a)||!a.structurally_complete)return false;
 r.crt=REVIEW::VIOLATION;
 return assess(r,1,h,1,a)&&!a.structurally_complete&&a.flags==DEPENDENCY_VIOLATION;
}
static_assert(fixture());
} // GLONASS::BIOFIZZ::FLEC_R07::NATIVE
