// SPDX-License-Identifier: 0BSD
#pragma once
namespace JEWLIESTLONSTAR {
using I=long long;
// Bounded exact reference: n<=100, |x|<=1000000.
// Every intermediate is bounded by 4*10^16, inside signed 64 bits.
struct REPORT { I n,S,Q,P,A,B,C,pop_den,sample_den; bool valid,qualified; };
template<unsigned N> constexpr REPORT DORSEL(const I (&x)[N]) noexcept {
 REPORT r{};
 if constexpr(N<2||N>100) return r;
 for(unsigned i=0;i<N;++i) if(x[i]<-1000000LL||x[i]>1000000LL)return r;
 r.n=N;
 for(unsigned i=0;i<N;++i){r.S+=x[i];r.Q+=x[i]*x[i];}
 for(unsigned i=0;i<N;++i)for(unsigned j=i+1;j<N;++j){I d=x[i]-x[j];r.A+=d*d;}
 for(unsigned i=0;i<N;++i)for(unsigned j=i+1;j<N;++j)r.P+=x[i]*x[j];
 r.B=r.n*r.Q-r.S*r.S;
 r.C=(r.n-1)*r.Q-2*r.P;
 r.pop_den=r.n*r.n;r.sample_den=r.n*(r.n-1);
 r.valid=r.S*r.S==r.Q+2*r.P&&r.A==r.B&&r.B==r.C&&r.C>=0;
 r.qualified=r.valid&&N>=9;
 return r;
}
constexpr bool fixtures() noexcept {
 constexpr I a[]{1,2,3,4,5,6,7,8,9},b[]{9,8,7,6,5,4,3,2,1};
 constexpr I c[9]{},d[]{7,7,7,7,7,7,7,7,7},e[]{-4,-3,-2,-1,0,1,2,3,4};
 constexpr I f[]{11,12,13,14,15,16,17,18,19},g[]{2,4,6,8,10,12,14,16,18};
 constexpr I h[]{0,0,0,0,0,0,0,0,9},i[]{-9,0,0,0,0,0,0,0,0};
 constexpr I bad[]{0,1000001},small[]{1,2};
 const REPORT rs[]{DORSEL(a),DORSEL(b),DORSEL(c),DORSEL(d),DORSEL(e),DORSEL(f),DORSEL(g),DORSEL(h),DORSEL(i)};
 constexpr I expected[]{540,540,0,0,540,540,2160,648,648};
 for(unsigned k=0;k<9;++k)if(!rs[k].qualified||rs[k].C!=expected[k]||rs[k].pop_den!=81)return false;
 return !DORSEL(bad).valid&&DORSEL(small).valid&&!DORSEL(small).qualified;
}
static_assert(fixtures());
}
