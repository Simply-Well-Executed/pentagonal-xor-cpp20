// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_FIVEFOLD.hpp"
#include "../include/BOOLEANSTAR_CALCI_COMPLEXITY.hpp"
namespace C=BOOLEANSTAR::CALCI;
namespace X=C::Complexity;
constexpr bool fixtures() noexcept {
    constexpr C::Pair p{{3,1,true},{4,1,true}};
    if(!C::qualified(p)||C::determinant(p).n!=25||
       !C::equal(C::inverse(p),{{3,25,true},{-4,25,true}}))return false;
    if(C::qualified({})||C::valid(C::make(1,0)))return false;
    C::Kernel bank[32]{};
    for(unsigned i=0;i<32;++i)bank[i]={{{0,1,true},{1,1,true}},C::U(1)<<i,0,true};
    C::FoldReceipt f{};
    if(C::fivefold(bank,18,f)!=C::Status::qualified||f.compositions!=31||
       f.levels!=5||f.ancestry!=0xffffffffULL||!C::equal(f.result,C::identity))return false;
    bank[1].ancestry=1;if(C::fivefold(bank,18,f)!=C::Status::invalid)return false;
    C::Kernel a{p,1,0,true},b{C::identity,2,0,true},child{};
    if(C::combine(a,b,18,child)!=C::Status::qualified||child.born!=19||child.ancestry!=3||
       C::active(child,36)||!C::active(child,37)||C::active(child,119))return false;
    constexpr unsigned weights[]{0,1,2,3,4};
    X::Result s{},r{};
    if(X::coefficient(weights,5,5,s)!=X::Status::complete||
       X::exhaustive(weights,5,5,r)!=X::Status::complete||s.count!=4||r.count!=4)return false;
    constexpr X::Clause clauses[]{{{1,2,3}},{{-1,-2,-3}}};
    return X::sat_fold(clauses,2,3,s)==X::Status::complete&&
       X::sat_reference(clauses,2,3,r)==X::Status::complete&&s.count==6&&r.count==6;
}
static_assert(fixtures());
int main(){
    if(!fixtures())return 1;
    for(unsigned code=0;code<1024;++code){
        unsigned a[5]{},v=code;
        for(unsigned i=0;i<5;++i){a[i]=v%4;v/=4;}
        for(unsigned t=0;t<=15;++t){
            X::Result x{},y{};
            if(X::coefficient<16>(a,5,t,x)!=X::Status::complete||
               X::exhaustive(a,5,t,y)!=X::Status::complete||x.count!=y.count)return 2;
        }
    }
    for(unsigned a=0;a<8;++a)for(unsigned b=0;b<8;++b){
        X::Clause c[2]{};
        for(unsigned i=0;i<3;++i){c[0].lit[i]=(a&(1u<<i))?int(i+1):-int(i+1);
            c[1].lit[i]=(b&(1u<<i))?int(i+1):-int(i+1);}
        X::Result x{},y{};
        if(X::sat_fold(c,2,3,x)!=X::Status::complete||
           X::sat_reference(c,2,3,y)!=X::Status::complete||x.count!=y.count)return 3;
    }
    return 0;
}
