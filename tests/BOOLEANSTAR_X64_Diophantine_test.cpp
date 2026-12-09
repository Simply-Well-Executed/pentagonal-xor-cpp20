// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_X64_Diophantine.hpp"
namespace D=BOOLEANSTAR::Diophantine;
using A=D::Answer;using L=D::Alias;
constexpr bool fixtures() noexcept {
    if(D::intersect({0,48,6,true},{2,50,8,true})!=A::yes||
       D::intersect({0,48,6,true},{1,49,8,true})!=A::no||
       D::intersect({0,12,12,true},{4,20,16,true})!=A::no||
       D::intersect({-12,12,6,true},{-10,14,8,true})!=A::yes)return false;
    const auto a=D::overlap({{0,48,16,true},8},{{8,56,16,true},8});
    const auto b=D::overlap({{0,48,16,true},8},{{7,55,16,true},8});
    if(a.classification!=L::disjoint||!a.exact||b.classification!=L::may_overlap||!b.exact)return false;
    constexpr auto lo=BOOLEANSTAR::Affine::lo,hi=BOOLEANSTAR::Affine::hi;
    if(D::intersect({lo,hi,~D::U64(0),true},{hi,hi,0,true})!=A::yes)return false;
    const auto c=D::overlap<0>({{0,48,16,true},8},{{7,55,16,true},8});
    return !c.exact&&c.classification==L::may_overlap;
}
static_assert(fixtures());
int main(){
    if(!fixtures())return 1;
    for(int a=-8;a<=8;++a)for(int b=-8;b<=8;++b)
    for(unsigned s=1;s<=5;++s)for(unsigned t=1;t<=5;++t)
    for(unsigned n=1;n<=4;++n)for(unsigned m=1;m<=4;++m){
        D::Progression x{a,a+D::I64(s)*(n-1),n==1?0u:s,true};
        D::Progression y{b,b+D::I64(t)*(m-1),m==1?0u:t,true};
        bool equal=false;
        for(unsigned i=0;i<n;++i)for(unsigned j=0;j<m;++j)
            equal|=a+D::I64(s)*i==b+D::I64(t)*j;
        if(D::intersect(x,y)!=(equal?A::yes:A::no))return 2;
        for(unsigned w=1;w<=4;++w)for(unsigned z=1;z<=4;++z){
            bool any=false,all=true;
            for(unsigned i=0;i<n;++i)for(unsigned j=0;j<m;++j){
                const D::I64 p=a+D::I64(s)*i,q=b+D::I64(t)*j;
                const bool hit=p<q+z&&q<p+w;any|=hit;all&=hit;
            }
            const auto r=D::overlap({x,w},{y,z});
            if(!r.exact||(r.classification==L::disjoint)!=!any||
               ((r.classification==L::identical||r.classification==L::must_overlap)&&!all))return 3;
        }
    }
    return 0;
}
