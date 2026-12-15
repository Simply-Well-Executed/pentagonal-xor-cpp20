// SPDX-License-Identifier: 0BSD
#pragma once
#include "SILVERLINE_BLOCKCHAIN.hpp"
namespace GLONASS::SILVERLINE::BLOCKCHAIN::WIRE {
inline constexpr U SCHEMA=0x534c424348000001ULL,BODY=168,SIZE=200;
struct FRAME {C::H::Byte bytes[SIZE]{};};
struct CONTENT {
 J::REPORT hierarchy{};
 C::H::Digest magazine{},custody{};
};
constexpr bool present(const C::H::Digest& d) noexcept {
 for(auto x:d.bytes)if(x)return true;return false;
}
constexpr bool valid(const CONTENT& x) noexcept {
 const auto& s=x.hierarchy.source;const auto& r=x.hierarchy.route;
 const auto& a=x.hierarchy.bytes;
 unsigned index=0;
 return O::L::lookup(s.pr,s.lot,index)&&r.partition==index&&
 s.catalog&&s.object&&s.revision&&r.executive&&r.area&&r.executive!=r.area&&
 a.payload.value<=a.book_archives.value&&a.magazine_manifest.value&&
 a.magazine_manifest.value<=~U(0)-a.book_archives.value&&
 a.subtotal.value==a.book_archives.value+a.magazine_manifest.value&&
 present(x.magazine)&&present(x.custody);
}
constexpr bool encode(const CONTENT& x,FRAME& out) noexcept {
 if(!valid(x))return false;
 const auto& b=x.hierarchy.source;const auto& r=x.hierarchy.route;
 const auto& a=x.hierarchy.bytes;
 const U words[]={SCHEMA,b.pr,b.lot,b.catalog,b.object,b.revision,
 r.executive,r.area,r.partition,a.payload.value,a.book_archives.value,
 a.magazine_manifest.value,a.subtotal.value};
 FRAME f{};
 for(unsigned j=0;j<13;++j)C::F::put(f.bytes+8*j,words[j]);
 for(unsigned j=0;j<32;++j){f.bytes[104+j]=x.magazine.bytes[j];f.bytes[136+j]=x.custody.bytes[j];}
 C::H::Digest d{};
 if(!C::F::digest(f.bytes,BODY,d))return false;
 for(unsigned j=0;j<32;++j)f.bytes[BODY+j]=d.bytes[j];
 out=f;return true;
}
constexpr bool decode(const FRAME& f,CONTENT& out) noexcept {
 C::H::Digest d{},seal{};
 for(unsigned j=0;j<32;++j)seal.bytes[j]=f.bytes[BODY+j];
 if(C::F::get(f.bytes)!=SCHEMA||!C::F::digest(f.bytes,BODY,d)||!C::H::equal(d,seal))return false;
 U v[13]{};for(unsigned j=0;j<13;++j)v[j]=C::F::get(f.bytes+8*j);
 CONTENT x{};
 x.hierarchy.source={v[1],v[2],v[3],v[4],v[5]};
 x.hierarchy.route={v[6],v[7],v[8]};
 x.hierarchy.bytes={{v[9]},{v[10]},{v[11]},{v[12]}};
 for(unsigned j=0;j<32;++j){x.magazine.bytes[j]=f.bytes[104+j];x.custody.bytes[j]=f.bytes[136+j];}
 if(!valid(x))return false;
 out=x;return true;
}
// The trailer equals the existing BLOCKCHAIN composite commitment.
constexpr C::STATUS verify(const FRAME& f,const C::H::Digest* independent,CONTENT& out) noexcept {
 CONTENT x{};if(!decode(f,x))return C::STATUS::CONTRADICTED;
 if(!independent)return C::STATUS::HOLD;
 C::H::Digest seal{};for(unsigned j=0;j<32;++j)seal.bytes[j]=f.bytes[BODY+j];
 if(!C::H::equal(seal,*independent))return C::STATUS::CONTRADICTED;
 out=x;return C::STATUS::READY;
}
inline constexpr bool RELEASE_HOLD=true;
}
