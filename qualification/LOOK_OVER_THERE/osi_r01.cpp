// SPDX-License-Identifier: 0BSD
#include "GLONASS_LOOK_OVER_THERE_OSI_R01.hpp"
namespace O=GLONASS::LOOK_OVER_THERE_OSI;
using E=O::FEATURE;using M=O::MODE;
template<class T> concept A=requires {T::template ADMIT<1,1,1>;};
template<class T> concept Q=requires {typename T::REQUEST;};
template<class T> concept R=requires {typename T::REPORT;};
template<class T> concept LA=requires {T::template LINKING_ADMIT<1,1,1>;};
template<class T> concept LB=requires {typename T::LINKING_BINDING;};
template<class T> concept LR=requires {typename T::LINKING_REPORT;};
template<class T> constexpr unsigned mask() noexcept {
 return unsigned(A<T>)+2u*unsigned(Q<T>)+4u*unsigned(R<T>)+8u*unsigned(LA<T>)+16u*unsigned(LB<T>)+32u*unsigned(LR<T>);
}
// Enumerate every subset using a type-only recursive selection. No runtime code.
template<unsigned Bits,unsigned I,E... Selected> constexpr bool check() noexcept {
 if constexpr(I==6){
  if constexpr(Bits==0)return mask<O::SURFACE<M::OSI_NONE>>()==0;
  else if constexpr(Bits==63)return mask<O::SURFACE<M::OSI_ALL>>()==63;
  else return mask<O::SURFACE<M::OSI_SELECTIVE,Selected...>>()==Bits;
 }else if constexpr(Bits&(1u<<I))return check<Bits,I+1,Selected...,static_cast<E>(I)>();
 else return check<Bits,I+1,Selected...>();
}
template<unsigned Bits=0> constexpr bool all_subsets() noexcept {
 if constexpr(Bits==64)return true;
 else return check<Bits,0>()&&all_subsets<Bits+1>();
}
using S=O::SURFACE<M::OSI_SELECTIVE,E::ADMIT,E::REQUEST,E::REPORT>;
using L=O::SURFACE<M::OSI_ALL>;
static_assert(all_subsets());
static_assert(S::ADMIT<1,1,1> == &GLONASS::COOKING11::T::LOOK_OVER_THERE::ADMIT<1,1,1>);
static_assert(L::LINKING_ADMIT<1,1,1> == &GLONASS::LINKING_LOOK_OVER_THERE::admit<1,1,1>);
static_assert(!O::valid<M::OSI_NONE,E::ADMIT>());
static_assert(!O::valid<M::OSI_ALL,E::ADMIT>());
static_assert(!O::valid<M::OSI_SELECTIVE>());
static_assert(!O::valid<M::OSI_SELECTIVE,E::ADMIT,E::ADMIT>());
static_assert(!O::valid<M::OSI_SELECTIVE,static_cast<E>(99)>());
static_assert(!O::valid<static_cast<M>(99)>());
static_assert(!O::valid<M::OSI_SELECTIVE,E::ADMIT,E::REQUEST,E::REPORT,E::LINKING_ADMIT,E::LINKING_BINDING,E::LINKING_REPORT>());
template<class X,class Y> struct SAME {static constexpr bool value=false;};
template<class X> struct SAME<X,X>{static constexpr bool value=true;};
static_assert(SAME<S::REQUEST,GLONASS::COOKING11::T::LOOK_OVER_THERE::REQUEST>::value);
static_assert(SAME<S::REPORT,GLONASS::COOKING11::T::LOOK_OVER_THERE::REPORT>::value);
static_assert(SAME<L::LINKING_BINDING,GLONASS::LINKING_LOOK_OVER_THERE::BINDING>::value);
static_assert(SAME<L::LINKING_REPORT,GLONASS::LINKING_LOOK_OVER_THERE::REPORT>::value);
// Author-only: no compilation, linking or native execution.
