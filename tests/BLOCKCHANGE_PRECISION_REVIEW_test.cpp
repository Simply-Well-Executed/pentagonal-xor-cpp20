// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PRECISION_REVIEW.hpp"
namespace P=GLONASS::BLOCKCHANGE::PRECISION;
namespace R=P::REVIEW;
struct HASHER {
 unsigned calls{};
 P::H::Digest digest{};
 P::NATIVE::IO operator()(const wchar_t*,P::H::Digest& out) noexcept {
  ++calls;out=digest;return P::NATIVE::IO::OBSERVED;
 }
};
int main(){
 P::CONTEXT c{};
 c.commit.bytes[0]=1;c.tree.bytes[0]=2;
 c.configuration.bytes[0]=3;c.protocol.bytes[0]=4;
 R::BUILD builds[R::TARGETS]{};
 for(unsigned j=0;j<R::TARGETS;++j){
  builds[j].target=j<P::ROSTER::automatic_count?P::U(j)+1:P::ROSTER::manual_id;
  builds[j].executable.bytes[0]=5;
 }
 P::SLOT slots[R::RUNS]{};
 if(!R::slots(builds,slots))return 1;
 HASHER h{};h.digest.bytes[0]=6;
 R::EVIDENCE evidence[R::RUNS]{};
 for(unsigned j=0;j<R::RUNS;++j)
  evidence[j]={{c,slots[j],h.digest,true,0},L"retained"};
 R::REPORT r{};
 if(!R::review(h,c,builds,evidence,R::RUNS,r)||!r.complete||
 r.checked_logs!=R::RUNS||r.account.passed!=R::RUNS)return 2;
 evidence[0].receipt.exit_code=7;
 evidence[1].log=nullptr;
 evidence[2].receipt.log.bytes[0]=9;
 if(!R::review(h,c,builds,evidence,R::RUNS-1,r)||r.complete||
 r.account.failed!=1||r.account.not_run!=1||
 r.unavailable_logs!=1||r.contradicted_logs!=1)return 3;
 evidence[1]=evidence[0];
 const auto calls=h.calls;
 if(R::review(h,c,builds,evidence,R::RUNS,r)||h.calls!=calls||
 r.account.not_run!=1)return 4;
 builds[1]=builds[0];
 if(R::slots(builds,slots))return 5;
 return R::RELEASE_HOLD?0:6;
}
