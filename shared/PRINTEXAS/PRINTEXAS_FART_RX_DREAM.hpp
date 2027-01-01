// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_PIXELS.hpp"
#include "PRINTEXAS_RX_DREAM.hpp"
namespace PRINTEXAS::FART_RX_DREAM {
namespace P=FART_PIXELS;namespace D=RX_DREAM;namespace W=FART_WIDTHS;
using U=P::U;using B=P::B;
// Exact digital complement, not calibrated printer pigment conversion.
// Preserve fourth byte separately in raw FART32. Source padding and headers
// remain in immutable original file, not in the derived pixel representation.
struct RECORD{W::WORD raw{};B cmy[3]{};};
struct BATCH{D::PAGE page{};U first{};unsigned count{};RECORD records[W::MAX_BATCH]{};};
constexpr bool forward(P::PIXEL p,RECORD& out) noexcept {
 RECORD r{};if(!P::pack_raw(p,r.raw))return false;
 r.cmy[0]=B(255-p.red);r.cmy[1]=B(255-p.green);r.cmy[2]=B(255-p.blue);
 out=r;return true;
}
constexpr bool reverse(const RECORD& r,P::PIXEL& out) noexcept {
 P::PIXEL p{};if(!P::unpack_raw(r.raw,p)||p.red!=255-r.cmy[0]||p.green!=255-r.cmy[1]||p.blue!=255-r.cmy[2])return false;
 out=p;return true;
}
// Bounded bridge to the inherited RX_DREAM PAGE and digital CMY input.
// Caller must authenticate original file custody before using derived data.
constexpr bool prepare(const B* file,U size,D::PAGE page,U first,unsigned count,BATCH& out) noexcept {
 P::LAYOUT layout{};
 if(!P::admit_bmp(file,size,size,layout)||!D::VALID(page)||page.width!=layout.width||page.height!=layout.height||
 !count||count>W::MAX_BATCH)return false;
 U pixels=D::BYTES(page)/3;
 if(first>=pixels||U(count)>pixels-first)return false;
 BATCH b{};b.page=page;b.first=first;b.count=count;
 for(unsigned i=0;i<count;++i){
  U k=first+i;P::PIXEL p{};
  if(!P::read_pixel(file,size,layout,k%page.width,k/page.width,p)||!forward(p,b.records[i]))return false;
 }
 out=b;return true;
}
// Export only validated CMY bytes, with absolute byte offset for DREAM.
// No delivery, PDF publication or inherited destination mutation here.
struct CMY_SEGMENT{U offset{};unsigned length{};B bytes[3*W::MAX_BATCH]{};};
constexpr bool cmy(const BATCH& b,CMY_SEGMENT& out) noexcept {
 if(!D::VALID(b.page)||!b.count||b.count>W::MAX_BATCH)return false;
 U pixels=D::BYTES(b.page)/3;
 if(b.first>=pixels||U(b.count)>pixels-b.first)return false;
 CMY_SEGMENT s{};s.offset=3*b.first;s.length=3*b.count;
 for(unsigned i=0;i<b.count;++i){P::PIXEL p{};if(!reverse(b.records[i],p))return false;
  for(unsigned j=0;j<3;++j)s.bytes[3*i+j]=b.records[i].cmy[j];
 }
 out=s;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
