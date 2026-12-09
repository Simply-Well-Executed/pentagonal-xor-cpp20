// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_X64_Congruence.hpp"
namespace C=BOOLEANSTAR::Congruence;
using A=C::Alias;
constexpr bool fixtures() noexcept {
    constexpr C::Footprint a{{0,48,16,true},8},b{{8,56,16,true},8};
    if(C::alias(a,b)!=A::disjoint)return false;
    if(C::alias(a,{{7,55,16,true},8})!=A::may_overlap)return false;
    if(C::alias({{0,12,12,true},1},{{4,20,16,true},1})!=A::disjoint)return false;
    if(C::alias<1>({{0,12,12,true},1},{{4,20,16,true},1})!=A::may_overlap)return false;
    if(C::alias(a,{})!=A::unknown)return false;
    const auto j=C::join({0,16,16,true},{8,24,16,true});
    if(j.first!=0||j.last!=24||j.stride!=8||!C::valid(j))return false;
    C::Progression t{};
    if(C::translate(j,-32,t)!=C::Status::validated||t.first!=-32||t.last!=-8||t.stride!=8)return false;
    C::Footprint f{};
    if(C::resolve({-64,0,false},{0,6,2,true},{BOOLEANSTAR::Affine::Base::rsp,0,8,8,true},40,f)!=C::Status::validated||
       f.starts.first!=-64||f.starts.last!=-16||f.starts.stride!=16)return false;
    constexpr auto lo=BOOLEANSTAR::Affine::lo,hi=BOOLEANSTAR::Affine::hi;
    if(!C::valid({lo,hi,~C::U64(0),true})||!C::contains({lo,hi,~C::U64(0),true},hi,hi)||
       C::contains({lo,hi,~C::U64(0),true},0,0))return false;
    return C::translate({hi,hi,0,true},1,t)==C::Status::overflow;
}
static_assert(fixtures());
// Independent exhaustive finite-set oracle over small signed coordinates.
int main(){
    if(!fixtures())return 1;
    for(int a=-8;a<=8;++a)for(int b=-8;b<=8;++b)
    for(unsigned sa=1;sa<=5;++sa)for(unsigned sb=1;sb<=5;++sb)
    for(unsigned na=1;na<=4;++na)for(unsigned nb=1;nb<=4;++nb)
    for(unsigned wa=1;wa<=4;++wa)for(unsigned wb=1;wb<=4;++wb){
        C::Footprint x{{a,a+C::I64(sa)*(na-1),na==1?0u:sa,true},wa};
        C::Footprint y{{b,b+C::I64(sb)*(nb-1),nb==1?0u:sb,true},wb};
        bool any=false,all=true;
        for(unsigned i=0;i<na;++i)for(unsigned j=0;j<nb;++j){
            const C::I64 p=a+C::I64(sa)*i,q=b+C::I64(sb)*j;
            const bool hit=p<q+wb&&q<p+wa;any|=hit;all&=hit;
        }
        const auto r=C::alias(x,y);
        if(r==A::unknown||(r==A::disjoint)!=!any||
           ((r==A::must_overlap||r==A::identical)&&!all))return 2;
    }
    return 0;
}
