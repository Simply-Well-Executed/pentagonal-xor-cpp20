// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_LITERACY_TEXTILE.hpp"
namespace L=GLONASS::LITERACY;
namespace T=L::TEXTILE;
using L::STATUS;
constexpr bool ROUNDTRIP(const T::YAWN::STRAND& s) noexcept {
 T::DARNING::FABRIC f{},g{};
 T::DOWELL::COIL c{};
 T::YAWN::STRAND recovered{};
 if(T::DARNING::WEAVE(s,2,f)!=STATUS::READY||
    T::DOWELL::WIND(f,3,c)!=STATUS::READY||
    T::DOWELL::UNWIND(c,g)!=STATUS::READY||
    T::DARNING::UNWEAVE(g,recovered)!=STATUS::READY||
    !T::YAWN::SAME(s,recovered)||f.size!=g.size)return false;
 for(unsigned i=0;i<f.size;++i)if(f.bytes[i]!=g.bytes[i])return false;
 T::DOWELL::WITNESS w{s,2,3,L::EVIDENCE::UNKNOWN};
 if(T::DOWELL::RECONCILE(c,w)!=STATUS::HOLD)return false;
 w.external_integrity=L::EVIDENCE::SUPPORTED;
 return T::DOWELL::RECONCILE(c,w)==STATUS::READY;
}
constexpr bool FIXTURES() noexcept {
 T::YAWN::STRAND s{};
 s.provenance={0x1020304050607080ULL,9,1,{}};
 for(unsigned i=0;i<32;++i)s.provenance.digest.bytes[i]=static_cast<unsigned char>(i*7);
 if(!ROUNDTRIP(s))return false;
 // LRI, Arabic alef with madda, ZWNJ, ZWJ, VS16, PDI, embedded NUL.
 const unsigned char raw[]={0xe2,0x81,0xa6,0xd8,0xa2,0xe2,0x80,0x8c,
  0xe2,0x80,0x8d,0xef,0xb8,0x8f,0xe2,0x81,0xa9,0};
 s.original.size=sizeof(raw);
 for(unsigned i=0;i<s.original.size;++i)s.original.bytes[i]=raw[i];
 if(!ROUNDTRIP(s))return false;
 T::DARNING::FABRIC f{};T::DOWELL::COIL c{};
 if(T::DARNING::WEAVE(s,2,f)!=STATUS::READY||T::DOWELL::WIND(f,3,c)!=STATUS::READY)return false;
 T::DOWELL::WITNESS w{s,2,3,L::EVIDENCE::SUPPORTED};
 auto bad=c;bad.core.diameter_denominator=16;
 if(T::DOWELL::RECONCILE(bad,w)!=STATUS::REJECTED)return false;
 bad=c;bad.turns++;
 if(T::DOWELL::RECONCILE(bad,w)!=STATUS::REJECTED)return false;
 bad=c;bad.receipt=4;
 if(T::DOWELL::RECONCILE(bad,w)!=STATUS::REJECTED)return false;
 w.external_integrity=L::EVIDENCE::CONTRADICTED;
 if(T::DOWELL::RECONCILE(c,w)!=STATUS::REJECTED)return false;
 w.external_integrity=L::EVIDENCE::SUPPORTED;
 for(unsigned i=0;i<c.size;++i){
  bad=c;bad.bytes[i]^=1;
  if(T::DOWELL::RECONCILE(bad,w)!=STATUS::REJECTED)return false;
 }
 s.original.size=2;s.original.bytes[0]=0xc0;s.original.bytes[1]=0xaf;
 if(T::DARNING::WEAVE(s,2,f)!=STATUS::REJECTED)return false;
 if(T::DARNING::WEAVE(w.original,1,f)!=STATUS::REJECTED)return false;
 return true;
}
bool CAPACITY_FIXTURES() noexcept {
 T::YAWN::STRAND s{};s.provenance={1,1,1,{}};
 for(unsigned i=0;i<L::CAPACITY;++i)s.original.bytes[i]=static_cast<unsigned char>('A'+i%26);
 const unsigned sizes[]={1,7,8,31,32,33,55,56,57,63,64,65,4095,4096};
 for(auto n:sizes){s.original.size=n;if(!ROUNDTRIP(s))return false;}
 s.original.size=L::CAPACITY+1;
 T::DARNING::FABRIC f{};
 return T::DARNING::WEAVE(s,2,f)==STATUS::REJECTED;
}
static_assert(T::DOWELL::AIRGAP{}.diameter_numerator==127);
static_assert(T::DOWELL::AIRGAP{}.diameter_denominator==15);
int main(){return FIXTURES()&&CAPACITY_FIXTURES()?0:1;}
