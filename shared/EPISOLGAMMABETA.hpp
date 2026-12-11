// SPDX-License-Identifier: 0BSD
#pragma once
#include "INFINITI_RATIONAL.hpp"
#include "PLATINIUM_MANIFEST_R01.hpp"
namespace GLONASS::EPISOLGAMMABETA {
namespace R=::SWE::economics::INFINITI_RATIONAL;
namespace Z=::GLONASS::PLATINIUM::MANIFEST_R01;
using U=R::U;
inline constexpr bool RELEASE_HOLD=true,BIOLOGICAL_VALIDATED=false;
inline constexpr char canonical_lane[]="B";
inline constexpr char designation[]="EPISOLGAMMABETA";
inline constexpr unsigned sigil_codepoints[]{0x025c,0x03b3,0x03b2};
inline constexpr U CHROMATID54=54; // repository additions, not a biological constant
enum class AXIS:unsigned { VOLUME,LENGTH,MASS,ENERGY,STABILITY };
enum class UNIT:unsigned { CUBIC_NANOMETRE,NANOMETRE,DALTON,ATTOJOULE,STABILITY_BUDGET };
enum class STATUS { HOLD,REJECTED,ADMITTED,EXCEEDS };
template<unsigned N> using Q=R::RATIONAL<N>;
// Each pair uses the same units: total usable resource and positive
// resource cost per base pair. Stability is a model-specific additive budget,
// not a universal thermodynamic law. No constants are inferred from Git data.
template<unsigned N> struct LIMIT {
 AXIS axis{};UNIT unit{};bool known{};
 U source{},protocol{};
 Q<N> available{},per_pair{};
};
template<unsigned N> struct INPUT {
 U container{},revision{},protocol{},occupied_bp{};
 LIMIT<N> limits[5]{};
};
template<unsigned N> struct REPORT {
 STATUS status{STATUS::HOLD};Q<N> exact_bound{};
 R::NAT<N> max_bp{},remainder{};unsigned limiting_mask{};
};
constexpr UNIT unit(AXIS a)noexcept{
 switch(a){
 case AXIS::VOLUME:return UNIT::CUBIC_NANOMETRE;
 case AXIS::LENGTH:return UNIT::NANOMETRE;
 case AXIS::MASS:return UNIT::DALTON;
 case AXIS::ENERGY:return UNIT::ATTOJOULE;
 case AXIS::STABILITY:return UNIT::STABILITY_BUDGET;
 }return static_cast<UNIT>(99);
}
template<unsigned N> constexpr bool nonnegative(const Q<N>&q)noexcept{
 return R::accounting(q)&&!q.negative;
}
// Compare exact fractions in double-width limbs; never round or wrap.
template<unsigned N> constexpr bool compare(const Q<N>&a,const Q<N>&b,int&out)noexcept{
 Q<2*N> x{},y{};
 if(R::resize(a,x)!=R::STATE::EXACT||R::resize(b,y)!=R::STATE::EXACT)return false;
 R::NAT<2*N> l{},r{};
 if(!R::mul(x.numerator,y.denominator,l)||!R::mul(y.numerator,x.denominator,r))return false;
 out=R::cmp(l,r);return true;
}
template<unsigned N> constexpr REPORT<N> evaluate(const INPUT<N>&in)noexcept{
 REPORT<N> out{};
 if(!in.container||!in.revision||!in.protocol){out.status=STATUS::REJECTED;return out;}
 bool missing=false;unsigned seen=0;
 for(unsigned i=0;i<5;++i){
  const auto&l=in.limits[i];unsigned a=static_cast<unsigned>(l.axis);
  if(a>=5||l.unit!=unit(l.axis)||(seen&(1u<<a))){out.status=STATUS::REJECTED;return out;}
  seen|=1u<<a;
  if(!l.known){missing=true;continue;}
  if(!l.source||l.protocol!=in.protocol||!nonnegative(l.available)||!nonnegative(l.per_pair)||R::zero(l.per_pair.numerator)){
   out.status=STATUS::REJECTED;return out;
  }
 }
 if(missing)return out;
 Q<N> minimum{};unsigned mask=0;
 for(unsigned i=0;i<5;++i){
  const auto&l=in.limits[i];Q<N> q{};
  if(R::quotient(l.available,l.per_pair,q)!=R::STATE::EXACT)return out;
  int cmp=0;if(mask&&!compare(q,minimum,cmp))return out;
  unsigned bit=1u<<static_cast<unsigned>(l.axis);
  if(!mask||cmp<0){minimum=q;mask=bit;}else if(!cmp)mask|=bit;
 }
 R::NAT<N> maximum{},rem{},occupied{};
 // Physical counts are integers. Exact rational bound and remainder are
 // retained; floor here is explicit feasible-integer selection, not truncation.
 if(!R::divmod(minimum.numerator,minimum.denominator,maximum,rem)||!R::import(in.occupied_bp,occupied))return out;
 out.exact_bound=minimum;out.max_bp=maximum;out.remainder=rem;out.limiting_mask=mask;
 out.status=R::cmp(occupied,maximum)<=0?STATUS::ADMITTED:STATUS::EXCEEDS;
 return out;
}
// ZORKING::ZIPPER_UNION integration: canonical B identity remains untouched.
// Derive the 54 witness from reconciliation; never convert leaf counts to bp.
template<unsigned N> bool chromatid54(const Z::LANE<N>(&lanes)[4])noexcept{
 Z::DELTA d{};
 return Z::reconcile(lanes,d)&&d.added_h==52&&d.added_b==2&&d.added_h+d.added_b==CHROMATID54&&
 ::GLONASS::PLATINIUM::TREE::eq(lanes[2].root,Z::pins[2].root);
}
template<unsigned N,unsigned M> REPORT<N> admit(const INPUT<N>&in,const Z::LANE<M>(&lanes)[4])noexcept{
 if(!chromatid54(lanes))return {};
 return evaluate(in);
}
}
