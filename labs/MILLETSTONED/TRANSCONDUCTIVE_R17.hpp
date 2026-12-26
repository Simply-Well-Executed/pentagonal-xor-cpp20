#pragma once
// SPDX-License-Identifier: 0BSD
#include "KORACK_R17.hpp"
namespace milletstoned::lot28 {
// Contact resistance in K/W, not an intrinsic material constant.
constexpr bool series(Ratio a,Ratio contact,Ratio b,Ratio& out){
 Ratio z{};return positive(a)&&positive(b)&&contact.d&&add(a,contact,z)&&add(z,b,out);
}
constexpr bool parallel(Ratio a,Ratio b,Ratio& out){
 Ratio x{},y{},sum{};return positive(a)&&positive(b)&&divide({1,1},a,x)&&divide({1,1},b,y)&&add(x,y,sum)&&divide({1,1},sum,out);
}
constexpr bool series_witness(Ratio a,Ratio c,Ratio b,Ratio total){
 Ratio x{},y{};return add(a,b,x)&&add(x,c,y)&&O::equal(y,total);
}
constexpr bool parallel_witness(Ratio a,Ratio b,Ratio total){
 Ratio sum{},lhs{},rhs{};
 return positive(a)&&positive(b)&&positive(total)&&add(a,b,sum)&&multiply(total,sum,lhs)&&multiply(a,b,rhs)&&O::equal(lhs,rhs);
}
struct Junction {Layer left{},right{};Ratio contact{};};
struct Network {Result left{},right{};Ratio resistance{},conductance{};};
constexpr bool transconductive(const Junction& j,Network& out){
 Network z{};Ratio unity{};
 if(!calculate(j.left,z.left)||!calculate(j.right,z.right)||!series(z.left.resistance,j.contact,z.right.resistance,z.resistance)||
 !series_witness(z.left.resistance,j.contact,z.right.resistance,z.resistance)||!divide({1,1},z.resistance,z.conductance)||
 !multiply(z.resistance,z.conductance,unity)||!O::equal(unity,{1,1}))return false;
 out=z;return true;
}
// User proposals retained as unqualified component conductance, W/K.
inline constexpr Ratio COPPER_PROPOSED{6337,1000},GOLD_PROPOSED{1337,1};
inline constexpr bool MATERIAL_QUALIFIED=false;
// Steady one-dimensional conduction only; no carrier or semiconductor claim.
}
