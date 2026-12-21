#pragma once
// SPDX-License-Identifier: 0BSD
#include "RECEIPT_R07.hpp"
namespace milletstoned::lot18 {
// Two immutable frames per generation: intent receipt then commit marker.
// Marker is the receipt SHA-256; an independently supplied expected receipt
// is mandatory for interpreting a partial or complete generation.
inline constexpr unsigned WAL_SIZE=SIZE+32;
struct Journal {B bytes[WAL_SIZE]{};};
constexpr bool journal(const Evidence& e,Journal& out){
 Wire w{};if(!encode(e,w))return false;
 Journal j{};for(unsigned i=0;i<SIZE;++i)j.bytes[i]=w.bytes[i];
 const auto d=seal(w);for(unsigned i=0;i<32;++i)j.bytes[SIZE+i]=d.bytes[i];
 out=j;return true;
}
enum class Recovery {invalid,partial,verified};
constexpr Recovery scan(const B* bytes,unsigned length,const Evidence& expected){
 Journal j{};if(length>WAL_SIZE||(!bytes&&length)||!journal(expected,j))return Recovery::invalid;
 for(unsigned i=0;i<length;++i)if(bytes[i]!=j.bytes[i])return Recovery::invalid;
 return length==WAL_SIZE?Recovery::verified:Recovery::partial;
}
constexpr bool linked(const Evidence& prior,const Evidence& next){
 Wire w{};return prior.sequence!=~U(0)&&next.sequence==prior.sequence+1&&
 next.utc_seconds>=prior.utc_seconds&&encode(prior,w)&&valid(next)&&H::equal(seal(w),next.previous);
}
// Never promote a torn tail or infer a previous flush from readable bytes.
constexpr bool recover(const B* bytes,unsigned length,const Evidence& prior,const Evidence& expected,Evidence& out){
 if(!linked(prior,expected)||scan(bytes,length,expected)!=Recovery::verified)return false;
 out=expected;return true;
}
}
