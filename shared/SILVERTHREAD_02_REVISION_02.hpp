// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERTHREAD_02.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_02::REVISION_02 {
enum class STATE { NOT_EVALUATED, FAIL, PASS };
struct REPORT { STATE point[5]; bool bond; };
constexpr STATE CHECK(bool v) noexcept {return v?STATE::PASS:STATE::FAIL;}
// Compare each supplied aggregate to a bounded recomputation; no arithmetic
// on untrusted aggregates. A shared-source check is not independent evidence.
template<unsigned N> constexpr REPORT AUDIT(const I (&x)[N],
 const JEWLIESTLONSTAR::REPORT& claimed) noexcept {
 REPORT out{};
 if constexpr(N<2||N>100){out.point[0]=STATE::FAIL;return out;}
 for(unsigned i=0;i<N;++i)if(x[i]<-1000000LL||x[i]>1000000LL){
  out.point[0]=STATE::FAIL;return out;
 }
 const auto r=JEWLIESTLONSTAR::DORSEL(x);
 out.point[0]=CHECK(N>=9&&claimed.n==r.n);
 out.point[1]=CHECK(claimed.S==r.S&&claimed.Q==r.Q&&claimed.P==r.P&&r.S*r.S==r.Q+2*r.P);
 out.point[2]=CHECK(claimed.A==r.A&&r.A==r.C);
 out.point[3]=CHECK(claimed.B==r.B&&r.B==r.C);
 out.point[4]=CHECK(claimed.C==r.C&&r.C>=0&&claimed.pop_den==r.pop_den&&claimed.sample_den==r.sample_den);
 out.bond=r.valid;
 for(unsigned i=0;i<5;++i)out.bond=out.bond&&out.point[i]==STATE::PASS;
 return out;
}
constexpr bool fixtures() noexcept {
 constexpr I x[]{1,2,3,4,5,6,7,8,9};
 const auto r=JEWLIESTLONSTAR::DORSEL(x);
 if(!AUDIT(x,r).bond)return false;
 auto bad=r;bad.A++;
 auto a=AUDIT(x,bad);
 if(a.bond||a.point[2]!=STATE::FAIL||a.point[3]!=STATE::PASS)return false;
 bad=r;bad.B++;a=AUDIT(x,bad);
 if(a.bond||a.point[3]!=STATE::FAIL||a.point[2]!=STATE::PASS)return false;
 bad=r;bad.Q++;a=AUDIT(x,bad);
 if(a.bond||a.point[1]!=STATE::FAIL||a.point[2]!=STATE::PASS)return false;
 bad=r;bad.sample_den++;if(AUDIT(x,bad).point[4]!=STATE::FAIL)return false;
 constexpr I y[]{1,1000001};
 return AUDIT(y,r).point[2]==STATE::NOT_EVALUATED;
}
static_assert(fixtures());
}
