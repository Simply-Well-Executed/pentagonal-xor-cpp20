// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_PENTAGONSTAR.hpp"
#include "GLONASS_MEMORYGON_BIND.hpp"
namespace GLONASS::MEMORYGON_SEAL_CUSTODY {
namespace O=MEMORYGON_ORIGIN;
namespace P=MEMORYGON_PENTAGONSTAR;
namespace B=MEMORYGON_BIND;
using U=O::U;
inline constexpr unsigned VERSION=1;
inline constexpr bool NATIVE_QUALIFIED=false,AUTHENTICATED=false,RELEASE_HOLD=true;
// Version 1 is logical 4:8:8 page subdivision, not physical storage geometry.
struct COORD {U bank{},subbank{},row{},sector{},byte{},bit{};};
constexpr bool same(COORD a,COORD b) noexcept {
 return a.bank==b.bank&&a.subbank==b.subbank&&a.row==b.row&&a.sector==b.sector&&a.byte==b.byte&&a.bit==b.bit;
}
constexpr bool join(unsigned banks,COORD c,U& out) noexcept {
 if(!banks||banks>8||c.bank>=banks||c.subbank>=16||c.row>=256||
 c.sector>=256||c.byte>=4096||c.bit>=8)return false;
 const U page=65536*c.subbank+256*c.row+c.sector;
 out=8*(O::BANK*c.bank+O::PAGE*page+c.byte)+c.bit;return true;
}
constexpr bool split(unsigned banks,U bit,COORD& out) noexcept {
 if(!banks||banks>8||bit>=U(banks)*O::BANK*8)return false;
 const U byte=bit/8,page=(byte/O::PAGE)%(O::BANK/O::PAGE);
 out={byte/O::BANK,page/65536,(page/256)%256,page%256,byte%O::PAGE,bit%8};return true;
}
constexpr bool reverse(U length,U ordinal,U& out) noexcept {
 if(!length||ordinal>=length)return false;
 out=length-1-ordinal;return true;
}
constexpr bool reverse_range(unsigned banks,U first,U length,U ordinal,U& out) noexcept {
 if(!banks||banks>8)return false;
 const U limit=U(banks)*O::BANK*8;U offset{};
 if(first>=limit||length>limit-first||!reverse(length,ordinal,offset))return false;
 out=first+offset;return true;
}
// Three explicit levels: bank parent, logical page child, bit leaf.
// Identity is a tuple, not a digest or proof of authorization.
struct PARENT {unsigned version{},banks{};B::TOKEN binding{};};
struct CHILD {PARENT parent{};U page{};};
struct LEAF {CHILD child{};U byte{},bit{};};
constexpr bool valid(PARENT p) noexcept {
 return p.version==VERSION&&p.banks>=1&&p.banks<=8&&p.binding.bank<p.banks&&
 p.binding.arena&&p.binding.generation&&p.binding.worker&&p.binding.session;
}
constexpr bool same(PARENT a,PARENT b) noexcept {
 return a.version==b.version&&a.banks==b.banks&&B::same(a.binding,b.binding);
}
constexpr bool issue(PARENT p,COORD c,LEAF& out) noexcept {
 U addr{};if(!valid(p)||p.binding.bank!=c.bank||!join(p.banks,c,addr))return false;
 out={{p,65536*c.subbank+256*c.row+c.sector},c.byte,c.bit};return true;
}
constexpr bool resolve(LEAF l,PARENT expected,COORD& out) noexcept {
 if(!valid(expected)||!same(l.child.parent,expected)||l.child.page>=1048576||
 l.byte>=4096||l.bit>=8)return false;
 const U p=l.child.page;
 out={expected.binding.bank,p/65536,(p/256)%256,p%256,l.byte,l.bit};return true;
}
// Requires a live direct binding at the point of validation; external serialization
// must cover check and use. Does not grant access or authorize a reader.
template<unsigned N> constexpr bool resolve_live(const B::DIRECTORY<N>& d,LEAF l,PARENT expected,COORD& out) noexcept {
 return d.direct(expected.binding)&&resolve(l,expected,out);
}
constexpr bool regression() noexcept {
 U v=99,w{};COORD c{},s{};
 for(unsigned n=1;n<=8;++n){
  const U limit=U(n)*O::BANK*8;
  if(!split(n,limit-1,c)||!same(c,{n-1,15,255,255,4095,7})||
     !join(n,c,v)||v!=limit-1||split(n,limit,c)||
     !reverse_range(n,0,limit,0,w)||w!=limit-1||
     !reverse_range(n,0,limit,limit-1,w)||w||
     reverse_range(n,limit-1,2,0,w))return false;
 }
 // Compare field transitions against the existing independent split layout.
 for(unsigned i=0;i<4;++i){
  const auto face=static_cast<P::FACE>(i);const unsigned banks=1U<<i;
  const U steps[]={1,8,8192,32768,8388608,2147483648ULL,34359738368ULL};
  for(U x:steps)if(x<U(banks)*O::BANK*8)for(U y=x-1;y<=x;++y){
   P::COORD pc{};if(!split(banks,y,c)||!join(banks,c,v)||v!=y||
    !P::split_bit(face,false,y,pc)||pc.bank!=c.bank||
    pc.page!=65536*c.subbank+256*c.row+c.sector||
    pc.kib_in_page*1024+pc.byte_in_kib!=c.byte||pc.bit_in_byte!=c.bit)return false;
  }
 }
 v=99;if(join(8,{8,0,0,0,0,0},v)||join(8,{0,16,0,0,0,0},v)||
 join(8,{0,0,256,0,0,0},v)||join(8,{0,0,0,256,0,0},v)||
 join(8,{0,0,0,0,4096,0},v)||join(8,{0,0,0,0,0,8},v)||
 join(9,{},v)||reverse(0,0,v)||reverse(1,1,v)||v!=99)return false;
 B::DIRECTORY<3> d;B::TOKEN t{},fresh{};LEAF l{};
 if(!d.initialize(7,1,2)||!d.bind(1,2,1,{{4096}},t))return false;
 PARENT p{VERSION,2,t};c={1,3,4,5,6,7};
 if(!issue(p,c,l)||!resolve_live(d,l,p,s)||!same(c,s))return false;
 auto wrong=p;wrong.version=2;if(resolve(l,wrong,s))return false;
 wrong=p;wrong.binding.arena=8;if(resolve(l,wrong,s))return false;
 auto bad=l;bad.child.page=1048576;if(resolve(bad,p,s))return false;
 if(!d.drain(t)||resolve_live(d,l,p,s)||!d.unbind(t,true,true)||
 !d.bind(1,2,2,{{4096}},fresh)||resolve_live(d,l,p,s)||
 resolve(l,{VERSION,2,fresh},s)||!same(c,s))return false;
 return d.drain(fresh)&&d.unbind(fresh,true,true)&&d.audit();
}
static_assert(regression());
}
