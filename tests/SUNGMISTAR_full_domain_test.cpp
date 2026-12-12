// SPDX-License-Identifier: 0BSD
#include "../shared/SUNGMISTAR.hpp"
namespace S=PRINTEXAS::SUNGMISTAR;
int main() {
    unsigned long long visited=0;
    for(unsigned n=1;n<=S::LIMIT;++n) {
        for(unsigned i=0;i<n;++i) {
            unsigned j=0,k=0;
            if(!S::TAROMINT(i,n,j)||j>=n||
               !S::AEROMINT(j,n,k)||k!=i) return 1;
            if(!S::AEROMINT(i,n,j)||j>=n||
               !S::TAROMINT(j,n,k)||k!=i) return 2;
            ++visited;
        }
    }
    if(visited!=33558528ULL) return 3;
    unsigned out=42;
    if(S::TAROMINT(0,0,out)||S::AEROMINT(0,0,out)||
       S::TAROMINT(0,S::LIMIT+1,out)||S::AEROMINT(0,S::LIMIT+1,out)||
       S::TAROMINT(S::LIMIT,S::LIMIT,out)||
       S::AEROMINT(S::LIMIT,S::LIMIT,out)||out!=42) return 4;
    char source[S::LIMIT]{}, folded[S::LIMIT]{}, restored[S::LIMIT]{};
    for(unsigned i=0;i<S::LIMIT;++i) source[i]=char(32+i%95);
    const auto r=S::inspect(source,source,S::LIMIT,folded,restored,S::LIMIT);
    if(!r.exact||r.completed!=4||r.stamp.protocol!=S::PROTOCOL||
       r.stamp.count!=S::LIMIT) return 5;
    for(unsigned i=0;i<S::LIMIT;++i) {
        unsigned j=0;
        if(!S::TAROMINT(i,S::LIMIT,j)||folded[j]!=source[i]||
           restored[i]!=source[i]) return 6;
    }
    return 0;
}
