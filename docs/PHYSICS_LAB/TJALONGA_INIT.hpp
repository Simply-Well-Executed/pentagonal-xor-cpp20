// SPDX-License-Identifier: 0BSD
#pragma once
#include "NI.hpp"
#include "PUTINITOGETHER.hpp"
#include "AMERICANFOOTIE.hpp"
namespace TJALONGA_INIT {
using namespace GOLDENFOLD;
struct Packet { NI::Frame lanes[5]; unsigned count; bool valid; };
constexpr Packet send(Plan p,NI::Port port,U value) noexcept {
 if(!p.valid||!NI::valid(port)||value>mask(p.p))return {};
 Packet r{};r.count=(p.p.bits+6)/7;
 for(unsigned i=0;i<r.count;++i)r.lanes[i]=NI::transmit(port,static_cast<unsigned>((value>>(7*i))&127),p.epoch,true);
 r.valid=true;return r;
}
struct Result {U value;bool valid;};
constexpr Result receive(Plan p,NI::Port port,Packet r) noexcept {
 if(!p.valid||!r.valid||r.count!=(p.p.bits+6)/7||r.count>5)return {};
 U value=0;for(unsigned i=0;i<r.count;++i){auto v=NI::receive(r.lanes[i],port,p.epoch,true);if(v>=128)return {};value|=static_cast<U>(v)<<(7*i);}
 if(value>mask(p.p))return {};return {value,true};
}
constexpr bool practum() noexcept {
 const Mode modes[3]{Mode::quad16,Mode::octo24,Mode::hexa32};
 for(auto mode:modes){auto p=theory(mode,fixture,2,1);auto a=PUTINITOGETHER::initialize(p,0),b=PUTINITOGETHER::initialize(p,1);auto m=AMERICANFOOTIE::initialize(p);auto v=mask(p.p);
 if(!PUTINITOGETHER::load(a,p,0,v)||!PUTINITOGETHER::load(b,p,0,v))return false;
 for(unsigned bank=0;bank<2;++bank){auto packet=send(p,NI::Port::north,v);auto result=receive(p,NI::Port::south,packet);if(!result.valid||result.value!=v||!AMERICANFOOTIE::store(m,bank,0,result.value))return false;}
 if(!COREAO(p,AMERICANFOOTIE::read(m,0,0),AMERICANFOOTIE::read(m,1,0)))return false;
 }return true;
}
static_assert(practum());
}
