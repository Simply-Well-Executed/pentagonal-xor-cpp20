/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../../shared/BIOFIZZ/BIOFIZZ_FLEC_R07_NATIVE.hpp"
namespace N=GLONASS::BIOFIZZ::FLEC_R07::NATIVE;
constexpr N::RECEIPT synthetic() noexcept {
 N::DIGEST h{};h.byte[0]=1;N::RECEIPT r{};
 r.run=1;r.module=2;r.reviewer=3;r.start_utc_second=1;r.end_utc_second=2;
 r.source_manifest=h;r.binary=h;r.toolchain_log=h;r.build_log=h;r.test_log=h;r.import_log=h;r.dependency_log=h;
 r.cmake={3,30,0};r.ctest={3,30,0};r.powershell={7,7,0};
 r.windows=r.msvc=r.cpp20=r.offline=r.x64=true;
 r.build=r.test=N::RESULT::RECORDED_SUCCESS;r.authored=r.executed=r.passed=32;
 r.cre=r.crt=r.std_dependency=r.posix=r.network=r.transitive=r.static_link=N::REVIEW::CLEAN;
 return r;
}
int main(){
 const auto baseline=synthetic();N::ASSESSMENT a{};
 for(unsigned mask=0;mask<32;++mask){
  auto r=baseline;r.windows=(mask&1u)!=0;r.msvc=(mask&2u)!=0;
  r.cpp20=(mask&4u)!=0;r.offline=(mask&8u)!=0;r.x64=(mask&16u)!=0;
  if(!N::assess(r,2,baseline.source_manifest,32,a)||
   a.structurally_complete!=(mask==31)||a.flags!=(mask==31?0u:N::WRONG_PROFILE))return 1;
 }
 for(unsigned n=0;n<7;++n){
  auto r=baseline;
  N::REVIEW* f[]={&r.cre,&r.crt,&r.std_dependency,&r.posix,&r.network,&r.transitive,&r.static_link};
  *f[n]=N::REVIEW::UNREVIEWED;
  if(!N::assess(r,2,baseline.source_manifest,32,a)||a.flags!=N::UNREVIEWED)return 2;
  *f[n]=N::REVIEW::VIOLATION;
  if(!N::assess(r,2,baseline.source_manifest,32,a)||a.flags!=N::DEPENDENCY_VIOLATION)return 3;
 }
 auto r=baseline;r.executed=31;
 if(!N::assess(r,2,baseline.source_manifest,32,a)||a.flags!=N::COUNT_MISMATCH)return 4;
 r=baseline;r.test=N::RESULT::RECORDED_FAILURE;
 if(!N::assess(r,2,baseline.source_manifest,32,a)||a.flags!=N::TEST_FAILED)return 5;
 r=baseline;r.cmake.patch=1;
 if(!N::assess(r,2,baseline.source_manifest,32,a)||a.flags!=N::WRONG_PROFILE)return 6;
 r=baseline;r.source_manifest.byte[1]=1;
 if(!N::assess(r,2,baseline.source_manifest,32,a)||a.flags!=N::IDENTITY_MISMATCH)return 7;
 return N::fixture()&&N::RELEASE_HOLD?0:8;
}
