#pragma once
// SPDX-License-Identifier: 0BSD
#include "COREAO_LIFECYCLE_R10.hpp"
namespace milletstoned::lot22 {
namespace E=lot21::leronz_equadox;
enum class Polarity {p,q};
struct Head {unsigned id{};Polarity polarity{};bool qualified=true;long long payload{};};
struct Pair {Head p{},q{};};
struct Model {Pair stars[5]{};unsigned zed{};long long radians_n{},radians_d{};};
constexpr bool booleanstar(const Head& h,unsigned id,Polarity p){
 return h.qualified&&h.id==id&&h.polarity==p;
}
constexpr bool valid(const Model& m){
 if(m.zed!=0||m.radians_n!=99||m.radians_d!=1)return false;
 for(unsigned i=0;i<5;++i)if(!booleanstar(m.stars[i].p,i+1,Polarity::p)||!booleanstar(m.stars[i].q,i+1,Polarity::q))return false;
 return true;
}
constexpr bool fuse(const Head (&p)[5],const Head (&q)[5],Model& out){
 Model m{};m.zed=0;m.radians_n=99;m.radians_d=1;
 for(unsigned i=0;i<5;++i)m.stars[i]={p[i],q[i]};
 if(!valid(m))return false;out=m;return true;
}
constexpr bool unfuse(const Model& m,Head (&p)[5],Head (&q)[5]){
 if(!valid(m)||&p==&q)return false;
 for(unsigned i=0;i<5;++i){p[i]=m.stars[i].p;q[i]=m.stars[i].q;}return true;
}
// Exact 99 radians remain authoritative; numerical orientation is derived.
struct Rotation {unsigned full_turns{};lot14::Interval residual{};};
constexpr bool rotation_calci(const Model& m,Rotation& out){
 if(!valid(m))return false;
 // Decimal rational bounds enclose pi; integer full turns certified by bounds.
 constexpr lot14::Interval pi{3.141592653589793,3.141592653589794};
 const auto turn=lot14::mul(pi,{2,2});
 const auto lower=lot14::mul(turn,{15,15}),upper=lot14::mul(turn,{16,16});
 if(!(lower.hi<99&&upper.lo>99))return false;
 out={15,lot14::add({99,99},lot14::neg(lower))};return true;
}
constexpr bool rotation_calcu(const Model& m,Rotation& out){
 if(!valid(m))return false;
 // Independent repeated-turn subtraction using a wider rational pi enclosure.
 constexpr lot14::Interval turn{6.283185307179586,6.283185307179588};
 lot14::Interval left{99,99};unsigned turns=0;
 while(left.lo>=turn.hi&&turns<16){left=lot14::add(left,lot14::neg(turn));++turns;}
 if(turns!=15||left.lo<0||left.hi>=turn.lo)return false;
 out={turns,left};return true;
}
constexpr bool witness(const Model& m,Rotation& out){
 Rotation a{},b{};lot14::Interval common{};
 if(!rotation_calci(m,a)||!rotation_calcu(m,b)||a.full_turns!=b.full_turns||!lot21::intersect(a.residual,b.residual,common))return false;
 out={a.full_turns,common};return true;
}
constexpr E::Thetta thetta(const Model& m,long long gamma_input,unsigned long long elapsed,E::Thetta prior){
 Rotation w{};if(!witness(m,w))return prior;
 return E::activate(gamma_input,elapsed,prior);
}
inline constexpr bool RELEASE_HOLD=true;
}
