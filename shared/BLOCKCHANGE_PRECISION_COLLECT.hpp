// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PRECISION_NATIVE.hpp"
#include "BLOCKCHANGE_PRECISION_ROSTER.hpp"
namespace GLONASS::BLOCKCHANGE::PRECISION::COLLECT {
// Detached import of operator-observed exit status and retained files.
// Never launches a process or infers execution from a file's existence.
struct INPUT {
 CONTEXT context{};
 SLOT expected{};
 const char* label{};
 const wchar_t* executable{};
 const wchar_t* log{};
 bool executed=false;
 U exit_code{};
};
enum class STATE {INVALID,UNCERTAIN,CONFLICT,OBSERVED};
template<class HASHER> STATE collect(HASHER& hash,const INPUT& in,RECEIPT& out) noexcept {
 if(!valid(in.context)||!valid(in.expected)||!in.executed||
 in.exit_code>0xffffffffULL||!in.executable||!*in.executable||
 !in.log||!*in.log||!ROSTER::match(in.expected.target,in.expected.pass,in.label))
  return STATE::INVALID;
 H::Digest binary{},log{};
 if(hash(in.executable,binary)!=NATIVE::IO::OBSERVED)return STATE::UNCERTAIN;
 if(!H::equal(binary,in.expected.executable))return STATE::CONFLICT;
 if(hash(in.log,log)!=NATIVE::IO::OBSERVED||!present(log))return STATE::UNCERTAIN;
 RECEIPT candidate{in.context,in.expected,log,true,in.exit_code};
 out=candidate;return STATE::OBSERVED;
}
inline STATE collect_native(const INPUT& in,RECEIPT& out) noexcept {
 auto hash=[](const wchar_t* path,H::Digest& d) noexcept{return NATIVE::hash_file(path,d);};
 return collect(hash,in,out);
}
inline constexpr bool EXECUTION_AUTHENTICATED=false;
}
