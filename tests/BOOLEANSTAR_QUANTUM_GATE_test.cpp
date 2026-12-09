// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_QUANTUM_GATE.hpp"
namespace G=BOOLEANSTAR::QUANTUM_GATE;
constexpr bool fixtures() noexcept {
    if(!G::witness())return false;
    constexpr G::Footprint a{{0,48,16,true},8},b{{8,56,16,true},8},c{{7,55,16,true},8};
    G::Target q{true};
    if(G::byte_overlap(a,b,q)!=G::Status::applied||!q.q)return false;
    if(G::byte_overlap(a,c,q)!=G::Status::applied||q.q)return false;
    if(G::byte_overlap(a,c,q)!=G::Status::applied||!q.q)return false;
    if(G::byte_overlap<0>(a,c,q)!=G::Status::hold||!q.q)return false;
    return G::byte_overlap(a,{},q)==G::Status::hold&&q.q;
}
static_assert(fixtures());
int main(){
    if(!fixtures())return 1;
    for(int a=-8;a<=8;++a)for(int b=-8;b<=8;++b)
    for(unsigned s=1;s<=5;++s)for(unsigned t=1;t<=5;++t)
    for(unsigned n=1;n<=4;++n)for(unsigned m=1;m<=4;++m){
        const G::Progression x{a,a+G::D::I64(s)*(n-1),n==1?0u:s,true};
        const G::Progression y{b,b+G::D::I64(t)*(m-1),m==1?0u:t,true};
        bool hit=false;
        for(unsigned i=0;i<n;++i)for(unsigned j=0;j<m;++j)
            hit|=a+G::D::I64(s)*i==b+G::D::I64(t)*j;
        for(unsigned bit=0;bit<2;++bit){
            G::Target q{bit!=0};
            if(G::intersection(x,y,q)!=G::Status::applied||q.q!=((bit!=0)!=hit))return 2;
            if(G::intersection(x,y,q)!=G::Status::applied||q.q!=(bit!=0))return 3;
        }
    }
    return 0;
}
