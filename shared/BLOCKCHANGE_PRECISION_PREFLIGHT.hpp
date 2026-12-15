// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PRECISION_ROSTER.hpp"
namespace GLONASS::BLOCKCHANGE::PRECISION::PREFLIGHT {
// Explicit host declarations. A digest does not authenticate the host.
struct ENVIRONMENT {
 U msvc{},msvc_full{},language{},cmake_major{},cmake_minor{},cmake_patch{};
 U architecture{}; // 1=x86, 2=x64, 3=ARM64
 bool windows{},native_msvc{},offline{},clean_source{},testing{},archive_only{};
 H::Digest flags{},build_configuration{},windows_version{},ctest_version{};
};
enum class STATE {HOLD,CONTRADICTED,ADMISSIBLE};
constexpr STATE assess(const ENVIRONMENT& e) noexcept {
 if(!e.windows||!e.native_msvc||!e.offline||!e.clean_source||
 !e.testing||e.archive_only||e.language!=202002||
 e.architecture<1||e.architecture>3||e.cmake_major!=3||
 e.cmake_minor!=30||e.cmake_patch!=0)return STATE::CONTRADICTED;
 if(!e.msvc||!e.msvc_full||!present(e.flags)||!present(e.build_configuration)||
 !present(e.windows_version)||!present(e.ctest_version))return STATE::HOLD;
 return STATE::ADMISSIBLE;
}
inline bool commitment(const ENVIRONMENT& e,H::Digest& out) noexcept {
 if(assess(e)!=STATE::ADMISSIBLE)return false;
 H::Stream h;H::Digest roster{};
 const U words[]={0x424350454e560001ULL,e.msvc,e.msvc_full,e.language,
 e.cmake_major,e.cmake_minor,e.cmake_patch,e.architecture,
 U(e.windows),U(e.native_msvc),U(e.offline),U(e.clean_source),U(e.testing),U(e.archive_only)};
 for(U v:words){
  H::Byte bytes[8]{};for(unsigned j=0;j<8;++j)bytes[j]=H::Byte(v>>(8*j));
  if(!h.update(bytes,8))return false;
 }
 if(!ROSTER::digest(roster))return false;
 return h.update(e.flags.bytes,32)&&h.update(e.build_configuration.bytes,32)&&
 h.update(e.windows_version.bytes,32)&&h.update(e.ctest_version.bytes,32)&&
 h.update(roster.bytes,32)&&h.finish(out);
}
inline constexpr bool RELEASE_HOLD=true;
}
