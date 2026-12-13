// SPDX-License-Identifier: 0BSD
#pragma once
#include "ALLISEE.hpp"
#include "SUNGMISTAR.hpp"
namespace GLONASS::ALLISEE::BINARY {
namespace G=::PRINTEXAS::SUNGMISTAR;
template<unsigned N> struct BLOB {
 static_assert(N>0&&N<=G::LIMIT);
 BLOB_TYPER type{};unsigned char bytes[N]{};
};
constexpr bool same_type(const BLOB_TYPER& a,const BLOB_TYPER& b) noexcept {
 return a.object==b.object&&a.type==b.type&&a.source==b.source&&a.revision==b.revision&&
 a.transaction==b.transaction&&a.maximum==b.maximum&&a.length==b.length&&a.value==b.value;
}
template<unsigned N> constexpr bool valid(const BLOB<N>& b) noexcept {
 return ALLISEE::valid(b.type)&&b.type.maximum<=N&&b.type.value==VALUE::PRESENT;
}
template<unsigned N> constexpr bool copy(const BLOB_VIEW& v,const S::I::WITNESS (&w)[7],BLOB<N>& out) noexcept {
 if(admit(v,w)!=STATUS::READY||v.type.maximum>N)return false;
 BLOB<N> b{};b.type=v.type;
 for(U i=0;i<v.type.length;++i)b.bytes[i]=v.bytes[i];
 out=b;return true;
}
template<unsigned N> constexpr bool exact(const BLOB<N>& a,const BLOB<N>& b) noexcept {
 if(!valid(a)||!valid(b)||!same_type(a.type,b.type))return false;
 for(U i=0;i<a.type.length;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return true;
}
// QUAERO local API: zero-based offset, exact requested count; no silent clipping.
template<unsigned N> constexpr bool read(const BLOB<N>& b,U offset,U count,unsigned char* out,U capacity) noexcept {
 if(!valid(b)||offset>b.type.length||count>b.type.length-offset||count>capacity||(!out&&count))return false;
 // Stage first, including when the caller's output aliases the source.
 unsigned char tmp[N]{};
 for(U i=0;i<count;++i)tmp[i]=b.bytes[offset+i];
 for(U i=0;i<count;++i)out[i]=tmp[i];
 return true;
}
// RESPONDEO exact byte comparison against independently supplied source.
template<unsigned N> constexpr bool verify_read(const BLOB<N>& b,U offset,const unsigned char* observed,U count) noexcept {
 if(!valid(b)||offset>b.type.length||count>b.type.length-offset||(!observed&&count))return false;
 for(U i=0;i<count;++i)if(b.bytes[offset+i]!=observed[i])return false;
 return true;
}
template<unsigned N> struct FOLD {U protocol{},permutation{};BLOB<N> value{};};
template<unsigned N> constexpr bool fold(const BLOB<N>& b,FOLD<N>& out) noexcept {
 if(!valid(b))return false;
 FOLD<N> f{};f.protocol=ALLISEE::PROTOCOL;f.permutation=G::PROTOCOL;f.value.type=b.type;
 const unsigned n=static_cast<unsigned>(b.type.length);
 for(unsigned i=0;i<n;++i){unsigned j=0;if(!G::TAROMINT(i,n,j))return false;f.value.bytes[j]=b.bytes[i];}
 out=f;return true;
}
template<unsigned N> constexpr bool restore(const FOLD<N>& f,const BLOB<N>& source,BLOB<N>& out) noexcept {
 if(f.protocol!=ALLISEE::PROTOCOL||f.permutation!=G::PROTOCOL||!valid(f.value)||!valid(source)||
 !same_type(f.value.type,source.type))return false;
 BLOB<N> b{};b.type=f.value.type;
 const unsigned n=static_cast<unsigned>(b.type.length);
 for(unsigned j=0;j<n;++j){unsigned i=0;if(!G::AEROMINT(j,n,i))return false;b.bytes[i]=f.value.bytes[j];}
 if(!exact(b,source))return false;out=b;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
