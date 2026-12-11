// SPDX-License-Identifier: 0BSD
#include "../shared/MINTREE.hpp"
#include "../shared/CATLS_CRDLES.hpp"
#include "../shared/SLNTEDOG.hpp"
#include "../shared/SLTNTDOG.hpp"
#include "../shared/SCANNINGSTAR.hpp"
#include "../shared/PEEKINGSTAR_COVERAGE.hpp"
#include "../shared/QUASEARSYS.hpp"
#include "../shared/PLATINIUM.hpp"

namespace {
using namespace GLONASS::PEEKINGSTAR;
constexpr WITNESS witness(U64 o,U64 id,U64 n=12,U64 len=4,U64 source=1) noexcept {
 return {STATE::MATCH,{source,2,3,4,id},o,len,n};
}
constexpr bool accepted(ADMISSION a) noexcept {return a==ADMISSION::ACCEPTED;}
constexpr bool coverage_cases() noexcept {
 COVERAGE_UNION<3> u{1,12};
 if(!accepted(u.admit(witness(4,3)))||!accepted(u.admit(witness(0,1)))||!accepted(u.admit(witness(2,2))))return false;
 auto r=u.report();auto c=r.coverage();auto l=r.loss();
 if(!r.valid||r.observations!=3||r.unique_bytes!=8||r.redundant_bytes!=4||r.unobserved_bytes!=4||c.numerator!=2||c.denominator!=3||l.numerator!=1||l.denominator!=3)return false;
 WITNESS first{};if(!u.observe(0,first)||first.provenance.observation_id!=3)return false;
 if(u.admit(witness(0,1))!=ADMISSION::DUPLICATE)return false;
 if(u.admit(witness(8,4))!=ADMISSION::CAPACITY_HOLD)return false;
 if(!u.freeze()||u.admit(witness(8,4))!=ADMISSION::FROZEN)return false;
 COVERAGE_UNION<3> separate{1,12},same{1,12},ordered{1,12};
 for(U64 i=0;i<3;++i){
 if(!accepted(separate.admit(witness(i*4,i+1)))||!accepted(same.admit(witness(0,i+1)))||!accepted(ordered.admit(witness(i*2,i+1))))return false;
 }
 if(separate.report().unique_bytes!=12||same.report().unique_bytes!=4||same.report().redundant_bytes!=8||ordered.report().unique_bytes!=r.unique_bytes)return false;
 COVERAGE_UNION<3> conflict{1,12};
 if(conflict.admit(witness(0,1,12,4,9))!=ADMISSION::SOURCE_MISMATCH)return false;
 if(conflict.admit(witness(10,1))!=ADMISSION::INVALID)return false;
 if(!accepted(conflict.admit(witness(0,1)))||conflict.admit(witness(4,1))!=ADMISSION::CONTRADICTION||conflict.report().valid||conflict.freeze())return false;
 COVERAGE_UNION<3> huge{1,~0ULL};
 for(U64 i=1;i<=3;++i)if(!accepted(huge.admit(witness(0,i,~0ULL,~0ULL))))return false;
 auto h=huge.report();return h.valid&&h.unique_bytes==~0ULL&&h.redundancy_overflow&&!huge.freeze();
}
constexpr bool scanner_cases() noexcept {
 SCANNER s{{THRICEWISE_L,12},{L,4},{1,2,3,4,0},MODE::THRICEWISE};
 for(U64 i=0;i<3;++i){auto w=s.next();auto c=w.coverage();auto l=w.loss();if(w.state!=STATE::MATCH||w.offset!=4*i||w.provenance.observation_id!=i+1||c.numerator!=1||c.denominator!=3||l.numerator!=2||l.denominator!=3)return false;}
 if(s.next().state!=STATE::EXHAUSTED)return false;
 SCANNER bad{{THRICEWISE_L,11},{L,4},{1,2,3,5,0},MODE::THRICEWISE};if(bad.next().state!=STATE::HOLD)return false;
 constexpr U8 a[]{65,65,65},b[]{65,65};
 SCANNER overlap{{a,3},{b,2},{1,2,3,6,0}};auto x=overlap.next();auto y=overlap.next();
 return x.state==STATE::MATCH&&x.offset==0&&y.state==STATE::MATCH&&y.offset==1&&overlap.next().state==STATE::EXHAUSTED;
}
struct JOIN {constexpr bool forward(unsigned& v,unsigned d)const noexcept{v+=d+1;return true;}constexpr bool reverse(unsigned& v,unsigned d)const noexcept{v-=d+1;return true;}};
constexpr bool topology_cases() noexcept {
 using namespace GLONASS;
 if(!CATLS_CRDLES::CATLS.loopback0())return false;
 for(U64 n=1;n<=32;++n){MINTREE::FOLD f{n};for(U64 i=0;i<n;++i)if(f.loopback0(i)!=MINTREE::STATE::PASS)return false;}
 MINTREE::FOLD max{~0ULL};if(max.loopback0(max.pairs())!=MINTREE::STATE::PASS||max.loopback0(~0ULL-1)!=MINTREE::STATE::PASS)return false;
 unsigned v=1;if(!SLNTEDOG::recursive_thricewise(v,JOIN{})||v!=7||!SLNTEDOG::reverse_thricewise(v,JOIN{})||v!=1)return false;
 SCANNINGSTAR::BOOLEANSTAR star;if(star.loopback0()!=SCANNINGSTAR::STATE::HOLD)return false;
 for(unsigned i=0;i<5;++i)if(!star.scan(i,true))return false;
 if(star.loopback0()!=SCANNINGSTAR::STATE::PASS)return false;
 PLATINIUM::OBSERVER14 o;if(o.freeze())return false;
 for(unsigned i=0;i<14;++i)if(!o.admit(static_cast<PLATINIUM::BOND>(i),true))return false;
 if(!o.freeze()||o.admit(PLATINIUM::BOND::ANCESTRY,false))return false;
 return QUASEARSYS::valid({QUASEARSYS::DIMENSION::D5,0,4,1,1,1,1,1,1});
}
static_assert(coverage_cases());
static_assert(scanner_cases());
static_assert(topology_cases());
}
int main(){return coverage_cases()&&scanner_cases()&&topology_cases()?0:1;}
