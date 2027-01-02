// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PIKINGSTAR_R06.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace P=GLONASS::BIOFIZZ::PIKINGSTAR_R06;using S=P::Status;using K=P::Kind;
constexpr bool boundaries(){
 P::Budget b{};P::Summary s{};P::Token a{},z{};
 if(b.initialize(7,P::ceiling,{1,4096,4097})!=S::PASS||!b.audit(s)||s.baseline!=16384)return false;
 if(b.reserve(K::TAPE,P::ceiling-16384,a)!=S::PASS||!b.audit(s)||s.available||s.high_water!=P::ceiling)return false;
 if(b.reserve(K::EVIDENCE,1,z)!=S::HOLD||z.ticket)return false;
 if(b.release(a)!=S::PASS||b.release(a)!=S::REJECTED)return false;
 if(b.reserve(K::MODEL,1,z)!=S::PASS||z.slot!=a.slot||z.ticket==a.ticket||b.release(a)!=S::REJECTED)return false;
 auto stale=z;++stale.epoch;
 if(b.release(stale)!=S::REJECTED||!b.audit(s)||s.leased!=4096||s.live!=1)return false;
 return b.release(z)==S::PASS&&b.audit(s)&&s.live==0&&s.high_water==P::ceiling;
}
constexpr bool slots(){
 P::Budget b{};P::Token t[P::capacity]{},x{};P::Summary s{};
 if(b.initialize(9,4096*40,{1,1,1})!=S::PASS)return false;
 for(unsigned i=0;i<P::capacity;++i)if(b.reserve(K::SCRATCH,1,t[i])!=S::PASS)return false;
 if(b.reserve(K::CUSTODY,1,x)!=S::HOLD||!b.audit(s)||s.live!=P::capacity)return false;
 for(unsigned i=0;i<P::capacity;++i)if(b.release(t[i])!=S::PASS)return false;
 return b.audit(s)&&!s.live&&s.available==4096*37;
}
static_assert(boundaries());static_assert(slots());
static_assert(P::Footprint<64>::wide_tape>0);
int main(){return boundaries()&&slots()?0:1;}
