// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_LOOK_OVER_THERE_R02.hpp"
#include "GLONASS_OCTOBER11.hpp"
#include "GLONASS_V_DAY_D_DAY.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R02.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R03.hpp"
// Compile-time API surface, not a security boundary or linker directive.
namespace GLONASS::LOOK_OVER_THERE_OSI {
namespace OCTOBER11_LADDERDI = ::GLONASS::OCTOBER11_LADDERDI;
namespace OCTOBER11 = ::GLONASS::OCTOBER11;
namespace V_DAY_D_DAY = ::GLONASS::V_DAY_D_DAY;
enum class MODE:unsigned { OSI_NONE, OSI_SELECTIVE, OSI_ALL };
enum class FEATURE:unsigned { ADMIT, REQUEST, REPORT, LINKING_ADMIT, LINKING_BINDING, LINKING_REPORT };
inline constexpr unsigned CATALOG_REVISION=1, FEATURE_COUNT=6;
inline constexpr bool RELEASE_HOLD=true,NATIVE_QUALIFIED=false;
constexpr unsigned bit(FEATURE f) noexcept {
 return unsigned(f)<FEATURE_COUNT?1u<<unsigned(f):0u;
}
inline constexpr unsigned ALL_MASK=(1u<<FEATURE_COUNT)-1;
template<MODE M,FEATURE... F> constexpr bool valid() noexcept {
 if constexpr(M==MODE::OSI_NONE||M==MODE::OSI_ALL)return sizeof...(F)==0;
 else if constexpr(M==MODE::OSI_SELECTIVE){
  if constexpr(sizeof...(F)==0||sizeof...(F)>=FEATURE_COUNT)return false;
  unsigned seen=0;
  bool ok=true;
  ((ok=ok&&bit(F)!=0&&!(seen&bit(F)),seen|=bit(F)),...);
  return ok;
 }else return false;
}
template<MODE M,FEATURE... F> requires(valid<M,F...>())
struct POLICY {
 static constexpr unsigned mask=M==MODE::OSI_ALL?ALL_MASK:(0u|...|bit(F));
 template<FEATURE X> static constexpr bool admitted=bit(X)!=0&&(mask&bit(X))!=0;
};
namespace LINKING_PATH {
namespace L=::GLONASS::OCTOBER11_LADDERDI_R03;
constexpr L::STATUS TX(const L::ROUTE& route,L::TRACE& trace) noexcept {return L::execute(route,trace);}
constexpr L::STATUS RX(const L::TRACE& trace,const L::ROUTE& route,unsigned& word) noexcept {return L::recover(trace,route,word);}
}
namespace DETAIL {
namespace W=::GLONASS::COOKING11::T::LOOK_OVER_THERE;
namespace L=::GLONASS::LINKING_LOOK_OVER_THERE;
// Each feature contributes exactly one public member or nothing.
// Function templates are constant pointers to canonical specializations,
// not runtime forwarding functions or mutable dispatch tables.
template<bool> struct A {};
template<> struct A<true> {
 template<unsigned N,unsigned B,unsigned R>
 static constexpr auto ADMIT=&W::ADMIT<N,B,R>;
};
template<bool> struct Q {};
template<> struct Q<true> {using REQUEST=W::REQUEST;};
template<bool> struct R {};
template<> struct R<true> {using REPORT=W::REPORT;};
template<bool> struct LA {};
template<> struct LA<true> {
 template<unsigned N,unsigned B,unsigned R>
 static constexpr auto LINKING_ADMIT=&L::admit<N,B,R>;
};
template<bool> struct LB {};
template<> struct LB<true> {using LINKING_BINDING=L::BINDING;};
template<bool> struct LR {};
template<> struct LR<true> {using LINKING_REPORT=L::REPORT;};
}
template<MODE M,FEATURE... F> requires(valid<M,F...>())
struct SURFACE final:
 DETAIL::A<POLICY<M,F...>::template admitted<FEATURE::ADMIT>>,
 DETAIL::Q<POLICY<M,F...>::template admitted<FEATURE::REQUEST>>,
 DETAIL::R<POLICY<M,F...>::template admitted<FEATURE::REPORT>>,
 DETAIL::LA<POLICY<M,F...>::template admitted<FEATURE::LINKING_ADMIT>>,
 DETAIL::LB<POLICY<M,F...>::template admitted<FEATURE::LINKING_BINDING>>,
 DETAIL::LR<POLICY<M,F...>::template admitted<FEATURE::LINKING_REPORT>> {
 SURFACE()=delete;
};
}
