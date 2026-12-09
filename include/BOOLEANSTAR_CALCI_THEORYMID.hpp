// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_CALCI_FIVEFOLD.hpp"
// THEORYMID/GEOMETRY/1. Geometry only; no inverse claim for cancellation.
namespace BOOLEANSTAR::CALCI::THEORYMID {
enum class Op:unsigned {fold,dutch,checker,counterfold};
struct Point {Q x{},y{},z{};};
constexpr Point vertices[4]{
    {{1,1,true},{1,1,true},{1,1,true}},
    {{1,1,true},{-1,1,true},{-1,1,true}},
    {{-1,1,true},{1,1,true},{-1,1,true}},
    {{-1,1,true},{-1,1,true},{1,1,true}}
};
constexpr bool valid(Point p) noexcept {return CALCI::valid(p.x)&&CALCI::valid(p.y)&&CALCI::valid(p.z);}
constexpr bool equal(Point a,Point b) noexcept {return CALCI::equal(a.x,b.x)&&CALCI::equal(a.y,b.y)&&CALCI::equal(a.z,b.z);}
constexpr Q radius2(Point p) noexcept {return add(add(mul(p.x,p.x),mul(p.y,p.y)),mul(p.z,p.z));}
struct PiArea {Q pi_coefficient{};};
constexpr PiArea pirsquared(Point p) noexcept {return {radius2(p)};}
constexpr bool cousin6dam(Point p,Point& out) noexcept {
    if(!valid(p))return false;
    auto d=add({1,1,true},radius2(p));
    Point q{div(p.z,d),div(p.x,d),div(p.y,d)};
    if(!valid(q))return false;
    out=q;return true;
}
constexpr bool tx(Point p,Op op,Point& out) noexcept {
    unsigned i=unsigned(op);
    if(i>=4||!valid(p))return false;
    auto v=vertices[i];
    Point q{mul(p.x,v.x),mul(p.y,v.y),mul(p.z,v.z)};
    if(!valid(q))return false;
    out=q;return true;
}
constexpr bool rx(Point p,Op op,Point& out) noexcept {return tx(p,op,out);}
struct Route {unsigned code{},depth{};};
constexpr bool valid(Route r) noexcept {return r.depth<=5&&r.code<(1u<<(2*r.depth));}
constexpr bool push(Route& r,Op op) noexcept {
    if(!valid(r)||r.depth==5||unsigned(op)>=4)return false;
    r.code=(r.code<<2)|unsigned(op);++r.depth;return true;
}
constexpr bool tx_route(Point p,Route r,Point& out) noexcept {
    if(!valid(r)||!valid(p))return false;
    for(unsigned i=r.depth;i;--i)if(!tx(p,Op((r.code>>(2*(i-1)))&3u),p))return false;
    out=p;return true;
}
constexpr bool rx_route(Point p,Route r,Point& out) noexcept {
    if(!valid(r)||!valid(p))return false;
    for(unsigned i=0;i<r.depth;++i)if(!rx(p,Op((r.code>>(2*i))&3u),p))return false;
    out=p;return true;
}
// Route witness remains authoritative; parity alone loses order.
struct Receipt {Route route{};Point result{};};
constexpr bool transmit(Point p,Route r,Receipt& out) noexcept {
    Point q{};if(!tx_route(p,r,q))return false;out={r,q};return true;
}
}
