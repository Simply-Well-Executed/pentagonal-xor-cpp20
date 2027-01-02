// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_FEARYRAGON.hpp"
namespace R=GLONASS::PIPELINE::FEARYRAGON;
using R::WORD;using R::METHOD;
constexpr bool BIT_SWEEP() noexcept {
 for(unsigned i=0;i<96;++i){
  WORD w{};R::D bit=R::D(1)<<(i%32);
  if(i<32)w.low=bit;else if(i<64)w.middle=bit;else w.high=bit;
  auto f=R::FOLD(w);WORD r{};
  if(!R::UNFOLD(f,r)||!R::SAME(w,r))return false;
  if(R::FITS(w,METHOD::CORE)!=(i<32)||R::FITS(w,METHOD::YIN)!=(i<64)||
     R::FITS(w,METHOD::AIRGAP)!=(i<69)||!R::FITS(w,METHOD::YANG))return false;
  auto witness=R::COREAO::PREPARE(w);
  if(R::COREAO::INSPECT(w,witness).awaits_reconciliation)return false;
 }
 return true;
}
static_assert(BIT_SWEEP());
int main(){
 if(!BIT_SWEEP()||!R::GEOMETRY())return 1;
 WORD source{0xffffffffu,0xffffffffu,0xffffffffu},out{};
 if(R::CONVERT(source,METHOD::YANG,METHOD::AIRGAP,out))return 2;
 if(!R::SAME(out,{}))return 3;
 auto folded=R::FOLD(source);
 if(folded.remainder!=0x07ffffffu||folded.airgap.high!=31)return 4;
 if(!R::UNFOLD(folded,out)||!R::SAME(out,source))return 5;
 folded.remainder=0x08000000u;
 if(R::UNFOLD(folded,out)||!R::SAME(out,source))return 6;
 auto w=R::COREAO::PREPARE(source);w.airgap.remainder^=1;
 if(R::COREAO::INSPECT(source,w).mismatches!=1)return 7;
 w=R::COREAO::PREPARE(source);w.yin^=1;w.yang.low^=1;
 if(R::COREAO::INSPECT(source,w).mismatches!=2)return 8;
 if(R::FITS(source,static_cast<METHOD>(70)))return 9;
 R::F::T::FOOTBALL descriptor{};R::F::T::QUALIFICATION qualification{};R::F::FUNSION funsion{};
 auto report=R::QUALIFY(source,R::COREAO::PREPARE(source),descriptor,qualification,funsion);
 if(!report.awaits_admission)return 10;
 return 0;
}
