// SPDX-License-Identifier: 0BSD
#pragma once
#include "PUTINITOGETHER_ISA.hpp"
namespace VERTEX_PRECOMPILER {
enum class Target { HCL,BASIC,SSE,SEE2,SSE2,SSE3,SSE4,X87,NATIVE_TCL,GFTC,SDL,WASM,LCD };
enum class Kind { symbolic,language,cpu,unknown,interface };
struct Entry { Target target; const char* label; Kind kind; };
inline constexpr Entry menu[13]{
 {Target::HCL,"HCL",Kind::symbolic},{Target::BASIC,"BASIC",Kind::language},
 {Target::SSE,"SSE",Kind::cpu},{Target::SEE2,"SEE2",Kind::unknown},
 {Target::SSE2,"SSE2",Kind::cpu},{Target::SSE3,"SSE3",Kind::cpu},
 {Target::SSE4,"SSE4",Kind::cpu},{Target::X87,"X87",Kind::cpu},
 {Target::NATIVE_TCL,"NATIVE TCL",Kind::language},{Target::GFTC,"GFTC",Kind::unknown},
 {Target::SDL,"SDL",Kind::interface},{Target::WASM,"WASM",Kind::interface},
 {Target::LCD,"LCD",Kind::unknown}};
inline constexpr unsigned lattice[3]{9,24,37};
inline constexpr unsigned lattice_total=70;
inline constexpr bool live_fill_qd=true,hcl_lut=true,software_preview=true;
enum class Status { hold,ready,invalid };
struct Evidence { bool cpu,os,backend,exact_equivalence; };
constexpr Status qualify(Target t,Evidence e) noexcept {
 unsigned i=static_cast<unsigned>(t);
 if(i>=13)return Status::invalid;
 if(menu[i].kind!=Kind::cpu)return Status::hold;
 return e.cpu&&e.os&&e.backend&&e.exact_equivalence?Status::ready:Status::hold;
}
static_assert(lattice[0]+lattice[1]+lattice[2]==lattice_total);
static_assert(qualify(Target::SEE2,{true,true,true,true})==Status::hold);
static_assert(qualify(Target::SSE2,{true,true,false,true})==Status::hold);
// Target inventory, not a compiler or native instruction backend.
// SSE4 variant unspecified; no language runtime or external dependency added.
}
