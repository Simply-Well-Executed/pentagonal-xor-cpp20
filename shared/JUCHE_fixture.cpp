// SPDX-License-Identifier: 0BSD
#include "JUCHE.hpp"
namespace {
constexpr bool witness() {
    char scratch[256]{}, a[2048]{}, b[2048]{};
    unsigned long n=0,m=0;
    const juche::line lines[]={{"A (B) \\ C",36,720}};
    if(!juche::seal(lines,1,scratch,256,a,2048,n)) return false;
    if(!juche::seal(lines,1,scratch,256,b,2048,m) || n!=m) return false;
    for(unsigned long i=0;i<n;++i) if(a[i]!=b[i]) return false;
    if(a[0]!='%' || a[n-1]!='\n') return false;
    juche::point p{36,720}, q{}, r{};
    if(!juche::mirror(p,612,q) || !juche::mirror(q,612,r)
       || r.x!=p.x || r.y!=p.y) return false;
    if(juche::seal(lines,1,scratch,256,b,1,m) || m!=0) return false;
    const juche::line bad[]={{"bad\nline",36,720}};
    if(juche::seal(bad,1,scratch,256,b,2048,m) || m!=0) return false;
    return true;
}
static_assert(witness());
}
int main() { return witness()?0:1; }
