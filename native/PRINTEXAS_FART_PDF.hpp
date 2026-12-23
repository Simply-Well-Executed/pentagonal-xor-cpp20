// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_ADMITTED_SOURCE.hpp"
namespace PRINTEXAS::FART_PDF {
namespace A=FART_ADMITTED_SOURCE;namespace F=FART_RX;namespace R=FART_RX_DREAM;namespace M=MEMORY_ADMISSION;
using U=F::U64;using B=unsigned char;
inline constexpr U MAX_POINTS=14400,OVERHEAD=4096;
struct RECEIPT {RX_DREAM::PAGE page{};F::FILE_WITNESS pdf{};};
using VERIFY_EXPORT=bool (*)(const RX_DREAM::PAGE&,const wchar_t*,void*) noexcept;
// Bounded, restricted PDF 1.4 single-page image XObject, DeviceRGB,
// uncompressed eight-bit samples. Not PDF/A, physical print calibration,
// or public release. One pixel per point; no claim about scanner DPI.
struct WRITER {
 F::BOUNDED_STREAM& stream;U position{},cap{};
 bool bytes(const B* p,unsigned n) noexcept {
  if(!p||position>cap||U(n)>cap-position)return false;
  ULONG done=0;if(stream.Write(p,n,&done)!=S_OK||done!=n)return false;position+=n;return true;
 }
 bool text(const char* p) noexcept {
  unsigned n=0;while(p[n])++n;return bytes(reinterpret_cast<const B*>(p),n);
 }
 bool number(U n,unsigned width=0) noexcept {
  B s[20]{};unsigned i=20;
  do{s[--i]=B('0'+n%10);n/=10;}while(n);
  if(width>20||width&&20-i>width)return false;
  while(width>20-i)s[--i]='0';
  return bytes(s+i,20-i);
 }
};
inline bool same_page(const RX_DREAM::PAGE& a,const RX_DREAM::PAGE& b) noexcept {
 return a.acquisition==b.acquisition&&a.revision==b.revision&&a.protocol==b.protocol&&a.calibration==b.calibration&&a.width==b.width&&a.height==b.height;
}
template<class READER>
inline bool encode_pixels(WRITER& w,READER& reader,const RX_DREAM::PAGE& page) noexcept {
 U total=RX_DREAM::BYTES(page);
 if(!total||page.width>MAX_POINTS||page.height>MAX_POINTS||w.cap<OVERHEAD||total>w.cap-OVERHEAD)return false;
 U offsets[6]{};
 if(!w.text("%PDF-1.4\n%\xE2\xE3\xCF\xD3\n"))return false;
 offsets[1]=w.position;if(!w.text("1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n"))return false;
 offsets[2]=w.position;if(!w.text("2 0 obj\n<< /Type /Pages /Kids [3 0 R] /Count 1 >>\nendobj\n"))return false;
 offsets[3]=w.position;if(!w.text("3 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 ")||!w.number(page.width)||!w.text(" ")||!w.number(page.height)||
 !w.text("] /Resources << /XObject << /Im0 4 0 R >> >> /Contents 5 0 R >>\nendobj\n"))return false;
 offsets[4]=w.position;if(!w.text("4 0 obj\n<< /Type /XObject /Subtype /Image /Width ")||!w.number(page.width)||!w.text(" /Height ")||!w.number(page.height)||
 !w.text(" /ColorSpace /DeviceRGB /BitsPerComponent 8 /Length ")||!w.number(total)||!w.text(" >>\nstream\n"))return false;
 U pixels=total/3;
 for(U first=0;first<pixels;){
  unsigned count=pixels-first>FART_WIDTHS::MAX_BATCH?FART_WIDTHS::MAX_BATCH:unsigned(pixels-first);
  B rgb[3*FART_WIDTHS::MAX_BATCH]{};
  if(!reader(first,count,rgb))return false;
  if(!w.bytes(rgb,3*count))return false;first+=count;
 }
 if(!w.text("\nendstream\nendobj\n"))return false;
 // Compute content length independently from the decimal dimensions.
 auto digits=[](U n){unsigned d=1;while(n>=10){n/=10;++d;}return d;};
 // "q\n" + w + " 0 0 " + h + " 0 0 cm\n/Im0 Do\nQ\n"
 U len=2+digits(page.width)+5+digits(page.height)+18;
 offsets[5]=w.position;if(!w.text("5 0 obj\n<< /Length ")||!w.number(len)||!w.text(" >>\nstream\n"))return false;
 U start=w.position;
 if(!w.text("q\n")||!w.number(page.width)||!w.text(" 0 0 ")||!w.number(page.height)||!w.text(" 0 0 cm\n/Im0 Do\nQ\n")||w.position-start!=len||
 !w.text("endstream\nendobj\n"))return false;
 U xref=w.position;if(!w.text("xref\n0 6\n0000000000 65535 f \n"))return false;
 for(unsigned i=1;i<6;++i)if(!w.number(offsets[i],10)||!w.text(" 00000 n \n"))return false;
 return w.text("trailer\n<< /Size 6 /Root 1 0 R >>\nstartxref\n")&&w.number(xref)&&w.text("\n%%EOF\n");
}
inline bool read_original_rgb(A::SOURCE& source,const RX_DREAM::PAGE& page,U first,unsigned count,B* rgb) noexcept {
 if(!rgb||!count||count>FART_WIDTHS::MAX_BATCH)return false;
 R::BATCH b{};if(!source.prepare(first,count,b)||!same_page(b.page,page))return false;
 for(unsigned i=0;i<count;++i){FART_PIXELS::PIXEL p{};if(!R::reverse(b.records[i],p))return false;
  rgb[3*i]=p.red;rgb[3*i+1]=p.green;rgb[3*i+2]=p.blue;}
 return true;
}
inline bool encode(WRITER& w,A::SOURCE& source,const RX_DREAM::PAGE& page) noexcept {
 auto reader=[&](U first,unsigned count,B* rgb) noexcept{return read_original_rgb(source,page,first,count,rgb);};
 return encode_pixels(w,reader,page);
}
// Explicit local candidate publication only. Failure preserves any partial
// file as evidence; no overwrite, deletion, printing or retry. Caller must
// separately authorize final release after independent parser validation.
inline bool publish(M::BUDGET& budget,A::SOURCE& source,const RX_DREAM::PAGE& page,const wchar_t* output,U cap,
 VERIFY_EXPORT authorize,void* context,RECEIPT& out) noexcept {
 U total=RX_DREAM::BYTES(page);
 if(!authorize||!source.ready()||!F::local_path(output)||!total||page.width>MAX_POINTS||page.height>MAX_POINTS||
 cap>F::STREAM_LIMIT||cap<OVERHEAD||total>cap-OVERHEAD)return false;
 M::BUDGET::LEASE scratch;if(!budget.reserve(sizeof(R::BATCH)+65536,scratch)||!authorize(page,output,context))return false;
 R::BATCH first{};if(!source.prepare(0,1,first)||!same_page(first.page,page))return false;
 F::BOUNDED_STREAM* s=nullptr;if(F::BOUNDED_STREAM::create(output,cap,&s)!=S_OK||!s)return false;
 WRITER writer{*s,0,cap};RECEIPT candidate{};candidate.page=page;
 bool ok=encode(writer,source,page)&&s->seal_original(candidate.pdf)==S_OK&&candidate.pdf.length==writer.position;
 if(!ok)s->abandon();s->Release();
 if(!ok||!F::observe_original(output,cap,candidate.pdf))return false;
 out=candidate;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
