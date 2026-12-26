#pragma once
// SPDX-License-Identifier: 0BSD
#include "THERMITE_CUSTODY_R15.hpp"
namespace milletstoned::lot27 {
namespace C=lot26;namespace M=lot18;
enum class Recovery {invalid,partial,verified};
constexpr Recovery prefix(const C::Receipt& e,const M::B* bytes,unsigned n){
 M::B expected[144]{};
 if(!C::encode(e,expected)||n>144||(!bytes&&n))return Recovery::invalid;
 for(unsigned i=0;i<n;++i)if(bytes[i]!=expected[i])return Recovery::invalid;
 return n==144?Recovery::verified:Recovery::partial;
}
constexpr bool recover(const C::Receipt& prior,const C::Receipt& next,const M::B* bytes,unsigned n,const C::T::F::Model& model,const C::T::Request& request,const C::T::Result& result,C::Receipt& out){
 M::H::Digest d{};
 if(!C::linked(prior,next)||prefix(next,bytes,n)!=Recovery::verified||!C::candidate(model,request,result,d)||!M::H::equal(d,next.candidate))return false;
 out=next;return true;
}
// Recovery is observation, not a prior flush acknowledgement.
}
