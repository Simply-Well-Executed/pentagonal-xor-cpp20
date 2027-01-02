// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_STREAM.hpp"
#include "../shared/PRINTEXAS/PRINTEXAS_RX_DREAM.hpp"
namespace PRINTEXAS::FART_PDF_VERIFY {
namespace F=FART_RX;using U=F::U64;using B=unsigned char;
// Restricted PDF 1.4 grammar, independently traversed from actual bytes.
// No writer offsets, writer length arithmetic, or search in binary streams.
struct CURSOR {
 HANDLE file;U size{},pos{},base{};unsigned used{};B buffer[4096]{};
 bool take(B& out) noexcept {
  if(pos>=size)return false;
  if(pos<base||pos-base>=used){
   LARGE_INTEGER at{};at.QuadPart=static_cast<LONGLONG>(pos);DWORD got=0;
   const DWORD n=size-pos>sizeof(buffer)?DWORD(sizeof(buffer)):DWORD(size-pos);
   if(!SetFilePointerEx(file,at,nullptr,FILE_BEGIN)||!ReadFile(file,buffer,n,&got,nullptr)||got!=n)return false;
   base=pos;used=got;
  }
  out=buffer[pos-base];++pos;return true;
 }
 bool literal(const char* s) noexcept {
  for(unsigned i=0;s[i];++i){B b{};if(!take(b)||b!=static_cast<B>(s[i]))return false;}return true;
 }
 bool decimal(U& out,unsigned fixed=0) noexcept {
  U value=0;unsigned n=0;
  while(!fixed||n<fixed){
   B b{};if(!take(b))return false;
   if(b<'0'||b>'9'){--pos;break;}
   const U d=b-'0';if(n==20||value>(~U{0}-d)/10)return false;
   value=value*10+d;++n;
  }
  if(!n||(fixed&&n!=fixed))return false;out=value;return true;
 }
 bool number(U expected,unsigned fixed=0) noexcept {U v=0;return decimal(v,fixed)&&v==expected;}
};
inline bool exact_plain_extent(HANDLE h,U bytes) noexcept {
 BY_HANDLE_FILE_INFORMATION info{};LARGE_INTEGER length{};
 return GetFileType(h)==FILE_TYPE_DISK&&GetFileInformationByHandle(h,&info)&&
 !(info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))&&
 GetFileSizeEx(h,&length)&&length.QuadPart>0&&U(length.QuadPart)==bytes;
}
// Caller holds both handles denying writers. Compare exact raw image payload
// with the completed RGB spool. No full-page allocation or marker scanning.
inline bool verify(HANDLE pdf,U length,HANDLE rgb,const RX_DREAM::PAGE& page) noexcept {
 const U total=RX_DREAM::BYTES(page);
 if(!total||page.width>14400||page.height>14400||!length||length>F::STREAM_LIMIT||total>=length||!exact_plain_extent(pdf,length)||!exact_plain_extent(rgb,total))return false;
 CURSOR p{pdf,length},raw{rgb,total};U object[6]{},declared=0;
 if(!p.literal("%PDF-1.4\n%\xE2\xE3\xCF\xD3\n"))return false;
 object[1]=p.pos;
 if(!p.literal("1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n"))return false;
 object[2]=p.pos;
 if(!p.literal("2 0 obj\n<< /Type /Pages /Kids [3 0 R] /Count 1 >>\nendobj\n"))return false;
 object[3]=p.pos;
 if(!p.literal("3 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 ")||!p.number(page.width)||!p.literal(" ")||!p.number(page.height)||
 !p.literal("] /Resources << /XObject << /Im0 4 0 R >> >> /Contents 5 0 R >>\nendobj\n"))return false;
 object[4]=p.pos;
 if(!p.literal("4 0 obj\n<< /Type /XObject /Subtype /Image /Width ")||!p.number(page.width)||
 !p.literal(" /Height ")||!p.number(page.height)||!p.literal(" /ColorSpace /DeviceRGB /BitsPerComponent 8 /Length ")||
 !p.number(total)||!p.literal(" >>\nstream\n"))return false;
 for(U i=0;i<total;++i){B a{},b{};if(!p.take(a)||!raw.take(b)||a!=b)return false;}
 if(!p.literal("\nendstream\nendobj\n"))return false;
 object[5]=p.pos;
 if(!p.literal("5 0 obj\n<< /Length ")||!p.decimal(declared)||!p.literal(" >>\nstream\n"))return false;
 U start=p.pos;
 if(!p.literal("q\n")||!p.number(page.width)||!p.literal(" 0 0 ")||!p.number(page.height)||
 !p.literal(" 0 0 cm\n/Im0 Do\nQ\n")||p.pos-start!=declared||!p.literal("endstream\nendobj\n"))return false;
 U xref=p.pos;
 if(!p.literal("xref\n0 6\n0000000000 65535 f \n"))return false;
 for(unsigned i=1;i<6;++i)if(!p.number(object[i],10)||!p.literal(" 00000 n \n"))return false;
 return p.literal("trailer\n<< /Size 6 /Root 1 0 R >>\nstartxref\n")&&p.number(xref)&&
 p.literal("\n%%EOF\n")&&p.pos==length&&raw.pos==total;
}
inline bool observe(const wchar_t* path,U cap,const F::FILE_WITNESS& expected,HANDLE rgb,const RX_DREAM::PAGE& page) noexcept {
 HANDLE h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 F::FILE_WITNESS got{};
 bool ok=F::capture_witness(h,cap,got)&&F::same_file_witness(expected,got)&&verify(h,got.length,rgb,page);
 if(!CloseHandle(h))ok=false;return ok;
}
inline constexpr bool RELEASE_HOLD=true;
}
