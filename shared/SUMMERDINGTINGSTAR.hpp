// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUMDINGTINGSTAR.hpp"
namespace GLONASS::SUMMERDINGTINGSTAR {
namespace S=SUMSTAR;
constexpr bool ordered(const S::WITNESS* w,unsigned n)noexcept {
 if(!w||n!=5)return false;
 // Contract sequence: verification, prefix, WAL, durable receipt, summary.
 for(unsigned i=0;i<n;++i)if(static_cast<unsigned>(w[i].face)!=i||(i&&w[i].sequence<=w[i-1].sequence))return false;
 return true;
}
}
