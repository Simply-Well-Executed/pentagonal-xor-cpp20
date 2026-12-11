// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUMMERDINGTINGSTAR.hpp"
namespace GLONASS::MIDSUMMERSTAR {
namespace S=SUMSTAR;
namespace M=SUMMARIZATION;
inline constexpr bool RELEASE_HOLD=true;
// Provider verifies original receipts and independently corroborates them.
// IDs alone are not authentication. No native release authority here.
template<class V> constexpr S::STATE qualify(const S::CONTEXT&c,const S::WITNESS* w,unsigned n,const M::RECORD& summary,const V&v)noexcept{
 if(n>5||(!w&&n))return S::STATE::REJECTED;
 auto r=S::evaluate(c,w,n,v);
 if(r.state==S::STATE::REJECTED)return r.state;
 if(n!=5)return S::STATE::HOLD;
 if(!SUMMERDINGTINGSTAR::ordered(w,n))return S::STATE::REJECTED;
 M::RECORD derived{};
 if(!M::derive(c,w,4,v,derived)||!M::same(derived,summary)||derived.passed!=15)return S::STATE::REJECTED;
 for(unsigned i=0;i<4;++i)if(w[4].observer==w[i].observer)return S::STATE::REJECTED;
 if(!v.verify_summary(w[4],derived)||!v.independent(c,w,n))return S::STATE::HOLD;
 return r.state;
}
}
