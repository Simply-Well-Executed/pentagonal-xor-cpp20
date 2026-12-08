// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERTHREAD_03_REVISION_03.hpp"
#include "SILVERTHREAD_02_REVISION_02.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_03::REVISION_04 {
namespace R=REVISION_03;
namespace D=JEWLIESTLONSTAR::SILVERTHREAD_02::REVISION_02;
struct CHECKED { I numerator; bool valid; };
constexpr CHECKED WITHIN(const LONGA& a) noexcept {
 if(!VALID(a))return {};
 return {R::WITHIN(a),true};
}
struct REPORT { R::REPORT composition; D::REPORT dorsel; bool bond; };
template<unsigned N> constexpr REPORT AUDIT(const LONGA& a,const LONGA& b,
 const JEWLIESTLONSTAR::REPORT& claimed) noexcept {
 REPORT out{};
 if constexpr(N<2||N>100)return out;
 auto c=FUSION_BOND(a,b);
 if(!c.valid||c.count!=N)return out;
 I x[N]{};
 for(unsigned i=0;i<N;++i)x[i]=c.records[i].value;
 out.composition=R::RECONCILE(a,b);
 out.dorsel=D::AUDIT(x,claimed);
 out.bond=out.composition.bond&&out.dorsel.bond;
 return out;
}
constexpr bool fixtures() noexcept {
 LONGA a{1,1,1,4,{},true},b{1,1,1,5,{},true};
 for(unsigned i=0;i<4;++i)a.records[i]={1,i+1ULL,1,static_cast<I>(i+1)};
 for(unsigned i=0;i<5;++i)b.records[i]={1,i+5ULL,1,static_cast<I>(i+5)};
 constexpr I x[]{1,2,3,4,5,6,7,8,9};
 auto claim=JEWLIESTLONSTAR::DORSEL(x);
 if(!AUDIT<9>(a,b,claim).bond||AUDIT<8>(a,b,claim).bond)return false;
 ++claim.A;auto r=AUDIT<9>(a,b,claim);
 if(r.bond||!r.composition.bond||r.dorsel.point[2]!=D::STATE::FAIL)return false;
 a.count=101;return !WITHIN(a).valid&&!AUDIT<9>(a,b,claim).bond;
}
static_assert(fixtures());
}
// Arithmetic only; no authentication, durable commit or independent evidence claim.
