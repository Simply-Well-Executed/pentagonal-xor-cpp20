// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_WIDTHS.hpp"
namespace PRINTEXAS::FART_PIXELS {
using U=unsigned long long;using B=unsigned char;
inline constexpr U MAX_FILE=1ULL<<30;
struct LAYOUT{U width{},height{},stride{},offset{},length{};unsigned bits{};bool top_down{};};
constexpr U le(const B* p,unsigned n) noexcept {U x=0;for(unsigned i=0;i<n;++i)x|=U(p[i])<<(8*i);return x;}
// Conservative subset: BITMAPINFOHEADER, BI_RGB 24/32-bit, no palette,
// exact file length, no trailing bytes. Other valid formats remain HOLD.
constexpr bool admit_bmp(const B* header,U available,U file_length,LAYOUT& out) noexcept {
 if(!header||available<54||file_length<54||file_length>MAX_FILE||header[0]!='B'||header[1]!='M'||
 le(header+2,4)!=file_length||le(header+6,4)||le(header+14,4)!=40||le(header+26,2)!=1||
 le(header+30,4)||le(header+46,4)||le(header+50,4))return false;
 U w=le(header+18,4),h=le(header+22,4),off=le(header+10,4),bits=le(header+28,2);
 if(!w||w>0x7fffffffULL||!h||h==0x80000000ULL||off<54||off>file_length||(bits!=24&&bits!=32))return false;
 bool top=(h&0x80000000ULL)!=0;if(top)h=0x100000000ULL-h;
 U row=w*(bits/8),stride=(row+3)&~U{3};
 if(!stride||h>(file_length-off)/stride||stride*h!=file_length-off)return false;
 U declared=le(header+34,4);if(declared&&declared!=stride*h)return false;
 out={w,h,stride,off,file_length,unsigned(bits),top};return true;
}
constexpr bool layout_valid(LAYOUT l) noexcept {
 if(!l.width||!l.height||l.width>0x7fffffffULL||l.height>0x7fffffffULL||
 (l.bits!=24&&l.bits!=32)||l.offset<54||l.length>MAX_FILE||l.offset>l.length)return false;
 U row=l.width*(l.bits/8),stride=(row+3)&~U{3};
 return stride&&stride==l.stride&&l.height<=(l.length-l.offset)/stride&&l.height*stride==l.length-l.offset;
}
constexpr bool pixel_offset(LAYOUT l,U x,U y,U& out) noexcept {
 if(!layout_valid(l)||x>=l.width||y>=l.height)return false;
 U row=l.top_down?y:l.height-1-y;
 out=l.offset+row*l.stride+x*(l.bits/8);return true;
}
struct PIXEL{B blue{},green{},red{},fourth{};};
constexpr bool read_pixel(const B* file,U size,LAYOUT l,U x,U y,PIXEL& out) noexcept {
 U pos=0;if(!file||size!=l.length||!pixel_offset(l,x,y,pos))return false;
 out={file[pos],file[pos+1],file[pos+2],l.bits==32?file[pos+3]:B{0}};return true;
}
// The four FART32 lanes carry the four raw octets in source order.
// They are storage labels, not a spectral or calibrated color transform.
constexpr bool pack_raw(PIXEL p,FART_WIDTHS::WORD& out) noexcept {
 return FART_WIDTHS::pack(FART_WIDTHS::WIDTH::FART32,{p.blue,p.green,p.red,p.fourth},out);
}
constexpr bool unpack_raw(const FART_WIDTHS::WORD& word,PIXEL& out) noexcept {
 FART_WIDTHS::CHANNELS c{};if(word.width!=FART_WIDTHS::WIDTH::FART32||!FART_WIDTHS::unpack(word,c))return false;
 out={B(c.torque),B(c.mirage),B(c.cyan),B(c.marine)};return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
