// SPDX-License-Identifier: 0BSD
#include "EQUINOX_R22.hpp"
namespace L=milletstoned::lot33;
int main(){
 L::Resistance one{};if(!L::bond(1,one)||one.ohms.n!=1||one.ohms.d!=1000000)return 1;
 L::Result r{};
 constexpr unsigned b[]={1,4,7,6,2};
 if(!L::calculate(b,L::Connection::series,r))return 2;
 if(!L::calculate(b,L::Connection::parallel,r))return 3;
 ++r.resistance.ohms.n;if(L::calcu(b,L::Connection::parallel,r))return 4;
 unsigned bad[]={1,4,7,6,3};if(L::calculate(bad,L::Connection::series,r))return 5;
 if(L::calculate(b,static_cast<L::Connection>(99),r))return 6;
 return 0;
}
