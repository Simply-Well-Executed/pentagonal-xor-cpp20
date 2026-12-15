// SPDX-License-Identifier: 0BSD
#pragma once
#include "ZODIARA.hpp"
#include "SUNGMISTAR.hpp"
namespace GLONASS::ZODIARA::CONSTELLATION {
namespace G=::PRINTEXAS::SUNGMISTAR;
struct QUERY_FOLD {
 U protocol{};unsigned count{};char folded[1024]{};
};
// The trusted original kernel is required for verification. The permutation
// is not encryption, authentication or a replacement for source custody.
constexpr bool fold(const KERNEL& k,QUERY_FOLD& out) noexcept {
 if(!ZODIARA::verify(k))return false;
 QUERY_FOLD f{};f.protocol=G::PROTOCOL;f.count=k.length;
 for(unsigned i=0;i<k.length;++i){
  unsigned j=0;if(!G::TAROMINT(i,k.length,j))return false;
  f.folded[j]=k.source[i];
 }
 out=f;return true;
}
constexpr bool restore(const QUERY_FOLD& f,const KERNEL& original,KERNEL& out) noexcept {
 if(!ZODIARA::verify(original)||f.protocol!=G::PROTOCOL||
    f.count!=original.length||!f.count||f.count>1024)return false;
 char source[1024]{};
 for(unsigned j=0;j<f.count;++j){
  unsigned i=0;if(!G::AEROMINT(j,f.count,i))return false;
  source[i]=f.folded[j];
 }
 for(unsigned i=0;i<f.count;++i)if(source[i]!=original.source[i])return false;
 KERNEL k{};if(ZODIARA::compile(source,f.count,k)!=STATUS::READY)return false;
 out=k;return true;
}
struct ROW_FOLD {U protocol{};U lane[11]{};};
constexpr bool fold(const S::ROW& row,ROW_FOLD& out) noexcept {
 if(!S::valid(row))return false;
 ROW_FOLD f{};f.protocol=G::PROTOCOL;
 for(unsigned i=0;i<11;++i){unsigned j=0;if(!G::TAROMINT(i,11,j))return false;f.lane[j]=S::axis(row,i);}
 out=f;return true;
}
// Keep canonical source authoritative, including unknown interval semantics.
constexpr bool restore(const ROW_FOLD& f,const S::ROW& original,S::ROW& out) noexcept {
 if(f.protocol!=G::PROTOCOL||!S::valid(original))return false;
 for(unsigned j=0;j<11;++j){
  unsigned i=0;if(!G::AEROMINT(j,11,i)||f.lane[j]!=S::axis(original,i))return false;
 }
 out=original;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
