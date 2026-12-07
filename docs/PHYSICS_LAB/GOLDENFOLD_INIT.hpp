// SPDX-License-Identifier: 0BSD
#pragma once
namespace GOLDENFOLD {
using U=unsigned long long;
enum class Mode: unsigned char { quad16, octo24, hexa32 };
struct Profile { unsigned groups,bits; bool valid; };
constexpr Profile profile(Mode m) noexcept {
 switch(m){case Mode::quad16:return {4,16,true};case Mode::octo24:return {8,24,true};case Mode::hexa32:return {6,32,true};}return {};
}
enum class ISA: unsigned char { portable,x86_64,arm64,riscv64,other };
struct Capabilities { ISA isa; unsigned physical_cores,logical_threads; bool coherent,clock_verified; };
struct Plan { Profile p; unsigned instances,workers; U epoch; bool valid; };
constexpr Plan theory(Mode m,Capabilities c,unsigned instances,U epoch) noexcept {
 auto p=profile(m);
 if(!p.valid||!epoch||instances<1||instances>2||c.physical_cores<instances||
 c.logical_threads<c.physical_cores||!c.coherent||!c.clock_verified)return {};
 // Group count is logical work partition count, not physical core count.
 unsigned demand=p.groups*instances;
 return {p,instances,c.physical_cores<demand?c.physical_cores:demand,epoch,true};
}
constexpr U mask(Profile p) noexcept {return p.valid&&(p.bits==16||p.bits==24||p.bits==32)?(1ULL<<p.bits)-1:0;}
struct Witness { U epoch; unsigned instance; U value; bool ready; };
constexpr bool COREAO(Plan p,Witness yin,Witness yang) noexcept {
 return p.valid&&p.instances==2&&yin.ready&&yang.ready&&yin.instance==0&&yang.instance==1&&
 yin.epoch==p.epoch&&yang.epoch==p.epoch&&yin.value<=mask(p.p)&&yang.value<=mask(p.p)&&yin.value==yang.value;
}
inline constexpr unsigned reference_hz=300; // simulation target, not material property
enum class Medium { unspecified, helium_candidate };
struct PhysicalResearch { Medium airgap; bool palladium_oscillator_verified, bias_conditioning_verified, isolation_verified; };
inline constexpr PhysicalResearch candidate{Medium::helium_candidate,false,false,false};
inline constexpr bool physical_qualified=false;
inline constexpr Capabilities fixture{ISA::portable,2,2,true,true};
inline constexpr auto dual=theory(Mode::quad16,fixture,2,1);
static_assert(dual.valid&&dual.workers==2&&mask(dual.p)==65535);
static_assert(COREAO(dual,{1,0,69,true},{1,1,69,true}));
static_assert(!COREAO(dual,{1,0,69,true},{1,1,70,true}));
static_assert(!COREAO(dual,{1,0,69,true},{2,1,69,true}));
static_assert(profile(Mode::octo24).bits==24&&profile(Mode::hexa32).groups==6);
}
