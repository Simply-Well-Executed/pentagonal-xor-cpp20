// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PAGEFILE_WRITEBACK.hpp"
namespace C=GLONASS::BLOCKCHANGE;
namespace P=C::PAGEFILE;
struct STORE {
 unsigned calls{},fail{};
 bool corrupt=false;
 bool persist_new(const P::RECORD& r,const P::WIRE&) noexcept {
  ++calls;
  return calls!=fail&&((calls==1&&r.kind==P::KIND::INTENT)||
   (calls==3&&r.kind==P::KIND::COMMIT));
 }
 bool write_flush_read(C::U,const P::BLOCK& b,P::BLOCK& out) noexcept {
  ++calls;if(calls==fail||calls!=2)return false;
  out=b;if(corrupt)out.bytes[4095]^=1;return true;
 }
};
int main(){
 C::F::FRAME f{};C::H::Digest d{};
 if(!C::F::encode({{4,3},8,12,34},f)||!C::F::digest(f.bytes,f.size,d))return 1;
 P::RECORD r{P::KIND::INTENT,1,{{1,2,3,4},0,f.size,1,d,C::STATE::WRITEBACK_PENDING}};
 P::ALLOCATOR a{};
 const P::WRITEBACK expected[]={P::WRITEBACK::OBSERVED,P::WRITEBACK::INTENT_UNCERTAIN,
 P::WRITEBACK::DATA_UNCERTAIN,P::WRITEBACK::COMMIT_UNCERTAIN};
 for(unsigned j=0;j<4;++j){
  r.page.offset=C::U(j)*4096;r.sequence=j+1;
  STORE s{};s.fail=j;
  if(P::writeback(s,a,r,f)!=expected[j]||!a.contains(r.page.offset)||
     s.calls!=(j?j:3))return 2;
  const auto before=s.calls;
  if(P::writeback(s,a,r,f)!=P::WRITEBACK::CONFLICT||s.calls!=before)return 3;
 }
 r.page.offset=4*4096;r.sequence=5;
 STORE s{};s.corrupt=true;
 if(P::writeback(s,a,r,f)!=P::WRITEBACK::DATA_UNCERTAIN||s.calls!=2)return 4;
 return P::NATIVE_QUALIFIED||P::EVICTION_AUTHORIZED?5:0;
}
