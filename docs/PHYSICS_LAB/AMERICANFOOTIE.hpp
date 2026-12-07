// SPDX-License-Identifier: 0BSD
#pragma once
#include "GOLDENFOLD_INIT.hpp"
namespace AMERICANFOOTIE {
using namespace GOLDENFOLD;
// Simulated retained storage, not a physical NVRAM driver.
struct Memory { U words[2][32]; bool present[2][32]; Plan plan; };
constexpr Memory initialize(Plan p) noexcept {Memory m{};m.plan=p;return m;}
constexpr bool store(Memory& m,unsigned bank,unsigned addr,U value) noexcept {
 if(!m.plan.valid||bank>=m.plan.instances||addr>=32||value>mask(m.plan.p))return false;
 m.words[bank][addr]=value;m.present[bank][addr]=true;return true;
}
constexpr Witness read(const Memory& m,unsigned bank,unsigned addr) noexcept {
 if(!m.plan.valid||bank>=m.plan.instances||addr>=32||!m.present[bank][addr])return {};
 return {m.plan.epoch,bank,m.words[bank][addr],true};
}
constexpr bool test() noexcept {auto m=initialize(dual);return !read(m,0,0).ready&&store(m,0,0,0)&&read(m,0,0).ready&&store(m,1,0,0)&&COREAO(dual,read(m,0,0),read(m,1,0));}
static_assert(test());
}
