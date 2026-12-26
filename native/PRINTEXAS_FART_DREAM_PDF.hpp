// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_DREAM_OUTPUT.hpp"
#include "PRINTEXAS_FART_PDF.hpp"
#include "PRINTEXAS_FART_PDF_VERIFY.hpp"
namespace PRINTEXAS::FART_DREAM_PDF {
namespace O=FART_DREAM_OUTPUT;namespace P=FART_PDF;namespace A=P::A;namespace F=P::F;namespace M=P::M;
using U=P::U;using B=P::B;
// Actual destination bytes, held read-only; compare each pixel against the
// admitted original's reversible projection. Never substitute original bytes
// for destination bytes. External completion and export approvals separate.
struct RECEIPT {O::RECEIPT destination{};F::FILE_WITNESS pdf{};};
struct READER {
 HANDLE file;A::SOURCE& original;const RX_DREAM::PAGE& page;
 bool operator()(U first,unsigned count,B* rgb) noexcept {
  if(!rgb||!count||count>FART_WIDTHS::MAX_BATCH)return false;
  U pixels=RX_DREAM::BYTES(page)/3;
  if(first>=pixels||U(count)>pixels-first)return false;
  LARGE_INTEGER at{};at.QuadPart=static_cast<LONGLONG>(first*3);DWORD got=0;
  B expected[3*FART_WIDTHS::MAX_BATCH]{};
  if(!SetFilePointerEx(file,at,nullptr,FILE_BEGIN)||!ReadFile(file,rgb,count*3,&got,nullptr)||got!=count*3||
   !P::read_original_rgb(original,page,first,count,expected))return false;
  unsigned diff=0;for(unsigned i=0;i<count*3;++i)diff|=rgb[i]^expected[i];return !diff;
 }
};
inline bool publish(M::BUDGET& budget,A::SOURCE& original,const wchar_t* rgb_path,const O::RECEIPT& destination,
 const wchar_t* pdf_path,U cap,O::VERIFY_COMPLETE verify,P::VERIFY_EXPORT authorize,void* context,RECEIPT& out) noexcept {
 const auto& page=destination.page;U total=RX_DREAM::BYTES(page);
 if(!verify||!authorize||!original.ready()||!F::local_path(rgb_path)||!F::local_path(pdf_path)||
 !destination.photon||!destination.ordinal||!destination.completion||!total||destination.rgb.length!=total||
 page.width>P::MAX_POINTS||page.height>P::MAX_POINTS||cap>F::STREAM_LIMIT||cap<P::OVERHEAD||total>cap-P::OVERHEAD)return false;
 M::BUDGET::LEASE scratch;
 if(!budget.reserve(sizeof(P::R::BATCH)+65536,scratch)||!verify(destination,context)||!authorize(page,pdf_path,context))return false;
 HANDLE h=CreateFileW(rgb_path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 F::FILE_WITNESS observed{};
 bool ok=F::capture_witness(h,F::STREAM_LIMIT,observed)&&F::same_file_witness(observed,destination.rgb);
 READER reader{h,original,page};
 // Validate the entire admitted destination before creating any PDF output.
 for(U i=0;ok&&i<total/3;){
  unsigned count=total/3-i>FART_WIDTHS::MAX_BATCH?FART_WIDTHS::MAX_BATCH:unsigned(total/3-i);
  B rgb[3*FART_WIDTHS::MAX_BATCH]{};ok=reader(i,count,rgb);i+=count;
 }
 F::BOUNDED_STREAM* stream=nullptr;RECEIPT candidate{};candidate.destination=destination;
 if(ok)ok=F::BOUNDED_STREAM::create(pdf_path,cap,&stream)==S_OK&&stream;
 if(ok){P::WRITER w{*stream,0,cap};ok=P::encode_pixels(w,reader,page)&&stream->seal_original(candidate.pdf)==S_OK&&candidate.pdf.length==w.position;}
 if(stream){if(!ok)stream->abandon();stream->Release();}
 if(ok)ok=FART_PDF_VERIFY::observe(pdf_path,cap,candidate.pdf,h,page);
 if(!CloseHandle(h))ok=false;
 if(!ok)return false;
 out=candidate;return true;
}
inline constexpr bool RELEASE_HOLD=true;
}
