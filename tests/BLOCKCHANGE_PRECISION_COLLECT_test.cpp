// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PRECISION_COLLECT.hpp"
namespace P=GLONASS::BLOCKCHANGE::PRECISION;
namespace C=P::COLLECT;
struct HASHER {
 unsigned calls{},fail{};
 P::H::Digest binary{},log{};
 P::NATIVE::IO operator()(const wchar_t*,P::H::Digest& out) noexcept {
  ++calls;if(calls==fail)return P::NATIVE::IO::UNCERTAIN;
  out=calls==1?binary:log;return P::NATIVE::IO::OBSERVED;
 }
};
int main(){
 C::INPUT in{};
 in.context.commit.bytes[0]=1;in.context.tree.bytes[0]=2;
 in.context.configuration.bytes[0]=3;in.context.protocol.bytes[0]=4;
 in.expected={1,1,{}};in.expected.executable.bytes[0]=5;
 in.label="CGMPX_test_pass01";in.executable=L"binary";in.log=L"log";
 in.executed=true;in.exit_code=7;
 HASHER h{};h.binary=in.expected.executable;h.log.bytes[0]=6;
 P::RECEIPT out{};
 if(C::collect(h,in,out)!=C::STATE::OBSERVED||h.calls!=2||
 P::assess(in.context,in.expected,&out)!=P::RESULT::FAIL)return 1;
 h.calls=0;in.executed=false;
 if(C::collect(h,in,out)!=C::STATE::INVALID||h.calls||out.exit_code!=7)return 2;
 in.executed=true;in.label="CGMPX_test_pass02";
 if(C::collect(h,in,out)!=C::STATE::INVALID||h.calls)return 3;
 in.label="CGMPX_test_pass01";h.binary.bytes[0]=9;
 if(C::collect(h,in,out)!=C::STATE::CONFLICT||h.calls!=1)return 4;
 h.calls=0;h.binary=in.expected.executable;h.fail=2;
 if(C::collect(h,in,out)!=C::STATE::UNCERTAIN||out.exit_code!=7)return 5;
 return C::EXECUTION_AUTHENTICATED?6:0;
}
