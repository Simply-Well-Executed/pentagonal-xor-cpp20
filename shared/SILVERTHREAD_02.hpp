// SPDX-License-Identifier: 0BSD
#pragma once
#include "JEWLIESTLONSTAR.hpp"
namespace JEWLIESTLONSTAR::SILVERTHREAD_02 {
enum class POINT:unsigned { DATUM, EXPANSION, PATH_A, PATH_B, DOMAIN };
struct WITNESS { POINT point; bool pass; };
struct STAR { WITNESS points[5]; bool bond; };
template<unsigned N> constexpr STAR DORSEL_STAR(const I (&x)[N]) noexcept {
 const auto r=JEWLIESTLONSTAR::DORSEL(x);
 STAR s{{
  {POINT::DATUM,r.valid&&r.n>=9},
  {POINT::EXPANSION,r.valid&&r.S*r.S==r.Q+2*r.P},
  {POINT::PATH_A,r.valid&&r.A==r.C},
  {POINT::PATH_B,r.valid&&r.B==r.C},
  {POINT::DOMAIN,r.valid&&r.C>=0&&r.pop_den>0&&r.sample_den>0}},true};
 for(unsigned i=0;i<5;++i)s.bond=s.bond&&s.points[i].pass;
 return s;
}
// Recompute all witnesses from the original array, not supplied aggregates.
template<unsigned N> constexpr bool FUSION_BOND(const I (&x)[N],const STAR& s) noexcept {
 const auto expected=DORSEL_STAR(x);
 if(!expected.bond||!s.bond)return false;
 for(unsigned i=0;i<5;++i)
  if(s.points[i].point!=expected.points[i].point||
     s.points[i].pass!=expected.points[i].pass)return false;
 return true;
}
constexpr bool fixtures() noexcept {
 constexpr I a[]{1,2,3,4,5,6,7,8,9},b[]{1,2},c[]{1,1000001};
 auto s=DORSEL_STAR(a);
 if(!FUSION_BOND(a,s)||DORSEL_STAR(b).bond||DORSEL_STAR(c).bond)return false;
 s.points[2].pass=false;if(FUSION_BOND(a,s))return false;
 s=DORSEL_STAR(a);s.points[2].point=POINT::PATH_B;
 return !FUSION_BOND(a,s);
}
static_assert(fixtures());
}
