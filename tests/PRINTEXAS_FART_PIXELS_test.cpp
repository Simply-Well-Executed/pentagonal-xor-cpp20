// SPDX-License-Identifier: 0BSD
#include "../shared/PRINTEXAS/PRINTEXAS_FART_RX_DREAM.hpp"
namespace P=PRINTEXAS::FART_PIXELS;namespace R=PRINTEXAS::FART_RX_DREAM;
constexpr void put(P::B* p,P::U value,unsigned n) noexcept {
 for(unsigned i=0;i<n;++i)p[i]=P::B(value>>(8*i));
}
constexpr void header(P::B* p,P::U size,P::U w,P::U h,unsigned bits) noexcept {
 p[0]='B';p[1]='M';put(p+2,size,4);put(p+10,54,4);put(p+14,40,4);
 put(p+18,w,4);put(p+22,h,4);put(p+26,1,2);put(p+28,bits,2);
}
constexpr bool fixture(){
 P::B file[70]{};header(file,70,2,2,24);
 // File-order bottom row, then top row; distinct padding sentinels.
 const P::B payload[16]={1,2,3,4,5,6,0xfa,0xfb,11,12,13,14,15,16,0xfc,0xfd};
 for(unsigned i=0;i<16;++i)file[54+i]=payload[i];
 P::LAYOUT l{};P::PIXEL px{};P::U pos=999;
 if(!P::admit_bmp(file,54,70,l)||l.stride!=8||l.top_down||!P::pixel_offset(l,0,0,pos)||pos!=62)return false;
 if(!P::read_pixel(file,70,l,0,0,px)||px.blue!=11||px.green!=12||px.red!=13||px.fourth)return false;
 pos=999;if(P::pixel_offset(l,2,0,pos)||pos!=999)return false;
 R::BATCH b{};R::CMY_SEGMENT c{};R::D::PAGE page{1,2,3,4,2,2};
 if(!R::prepare(file,70,page,0,4,b)||!R::cmy(b,c)||c.offset||c.length!=12)return false;
 const P::B expected[]={242,243,244,239,240,241,252,253,254,249,250,251};
 for(unsigned i=0;i<12;++i)if(c.bytes[i]!=expected[i])return false;
 if(!R::reverse(b.records[3],px)||px.blue!=4||px.green!=5||px.red!=6)return false;
 auto wrong=b.records[0];wrong.cmy[0]^=1;if(R::reverse(wrong,px))return false;
 if(R::prepare(file,70,page,0,129,b)||R::prepare(file,70,page,3,2,b))return false;
 for(unsigned i=0;i<16;++i)if(file[54+i]!=payload[i])return false;
 // Top-down 32-bit: fourth byte is preserved without assuming alpha.
 P::B other[62]{};header(other,62,2,0xffffffffULL,32);
 other[54]=21;other[55]=22;other[56]=23;other[57]=0xa5;
 if(!P::admit_bmp(other,62,62,l)||!l.top_down||l.stride!=8||
 !P::read_pixel(other,62,l,0,0,px)||px.fourth!=0xa5)return false;
 R::RECORD rec{};if(!R::forward(px,rec)||!R::reverse(rec,px)||px.fourth!=0xa5||px.red!=23)return false;
 // Fail closed on truncation, compression, signed height edge, short stride,
 // invalid offset and inconsistent image size.
 if(P::admit_bmp(other,53,62,l)||P::admit_bmp(other,62,61,l))return false;
 put(other+30,1,4);if(P::admit_bmp(other,62,62,l))return false;put(other+30,0,4);
 put(other+22,0x80000000ULL,4);if(P::admit_bmp(other,62,62,l))return false;put(other+22,0xffffffffULL,4);
 put(other+18,3,4);if(P::admit_bmp(other,62,62,l))return false;put(other+18,2,4);
 put(other+10,53,4);if(P::admit_bmp(other,62,62,l))return false;put(other+10,54,4);
 put(other+34,7,4);return !P::admit_bmp(other,62,62,l);
}
static_assert(fixture());
int main(){return fixture()?0:1;}
