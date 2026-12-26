#pragma once
// SPDX-License-Identifier: 0BSD
#include "SQUARE_NORT.hpp"
namespace milletstoned {
constexpr long long exact_root(long long x) {
 if(x<0||x>1000000000000000000LL) return -1;
 long long lo=0,hi=1000000000LL;
 while(lo<=hi) { const auto m=lo+(hi-lo)/2; const auto s=m*m;
 if(s==x) return m; if(s<x) lo=m+1; else hi=m-1; }
 return -1;
}
constexpr bool dash_botch(Fraction f,Fraction& out) {
 if(f.d<=0) return false;
 const auto n=exact_root(f.n),d=exact_root(f.d);
 if(n<0||d<=0) return false;
 out={n,d}; return true;
}
}
