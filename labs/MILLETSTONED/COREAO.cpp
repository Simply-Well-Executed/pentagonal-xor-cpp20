// SPDX-License-Identifier: 0BSD
#include "APPLICATION.hpp"
using namespace milletstoned;
constexpr bool receipts() {
 long long c=0; Fraction f{},g{},h{};
 return application({10,10},{7,6},{4,2},c)&&c==100
 && application({100,100},{97,96},{94,92},c)&&c==100
 && !application({0,0},{3,4},{6,8},c)
 && square_nort({49,5},f)&&f.n==2401&&f.d==25
 && cross_hash({49,5},{5,49},g)&&g.n==f.n&&g.d==f.d
 && dash_botch(g,h)&&h.n==49&&h.d==5
 && !cross_hash({1,2},{0,1},g)&&!dash_botch({2,1},h)
 && portion(90,Allocation::medium,f)&&f.n==90&&f.d==3
 && water_portion(90,Aquaphore::small,f)&&f.n==90&&f.d==9
 && mass_balance(90,10,70,15,5,10)
 && !mass_balance(90,10,70,15,5,11);
}
static_assert(receipts());
int main(){return receipts()?0:1;}
