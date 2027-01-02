// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_MEMORY_ADMISSION.hpp"
#include "PRINTEXAS_FART_TERMINAL.hpp"
#include "../shared/PRINTEXAS/PRINTEXAS_FART_RX_DREAM.hpp"
namespace PRINTEXAS::FART_ADMITTED_SOURCE {
namespace F=FART_RX;namespace P=FART_PIXELS;namespace R=FART_RX_DREAM;namespace M=MEMORY_ADMISSION;
// Authority authenticates the external terminal and its association with the
// page's revision, calibration and protocol. No implicit authorization.
using VERIFY_PAGE=bool (*)(const F::TERMINAL&,const RX_DREAM::PAGE&,void*) noexcept;
// One serialized reader. Budget outlives source. File sharing denies writers
// and deletion while open; no file-sized buffer or memory mapping.
class SOURCE {
 M::BUDGET::LEASE lease_{};HANDLE file_=INVALID_HANDLE_VALUE;
 P::LAYOUT layout_{};RX_DREAM::PAGE page_{};bool attempted_{},ready_{};
 bool read_at(P::U offset,P::B* bytes,DWORD count) noexcept {
  if(offset>layout_.length||count>layout_.length-offset)return false;
  LARGE_INTEGER pos{};pos.QuadPart=static_cast<LONGLONG>(offset);DWORD got=0;
  return SetFilePointerEx(file_,pos,nullptr,FILE_BEGIN)&&ReadFile(file_,bytes,count,&got,nullptr)&&got==count;
 }
 void close() noexcept {
  ready_=false;if(file_!=INVALID_HANDLE_VALUE){CloseHandle(file_);file_=INVALID_HANDLE_VALUE;}lease_.release();
 }
public:
 SOURCE()=default;SOURCE(const SOURCE&)=delete;SOURCE& operator=(const SOURCE&)=delete;
 ~SOURCE(){close();}
 bool open(M::BUDGET& budget,P::U scratch,const wchar_t* path,const F::TERMINAL& t,
 const RX_DREAM::PAGE& page,VERIFY_PAGE authority,void* context) noexcept {
  if(attempted_)return false;attempted_=true;
  // Reserve object plus a minimum working allowance; caller accounts for
  // remaining SDK, stack and process baseline. Not an OS-wide memory cap.
  if(!authority||!F::local_path(path)||!RX_DREAM::VALID(page)||
   t.receipt.state!=F::TRANSFER::COMPLETE||t.receipt.native_error||t.receipt.acquisition!=page.acquisition||
   !t.receipt.bytes||t.receipt.bytes!=t.original.length||t.original.length>P::MAX_FILE||
   scratch<sizeof(R::BATCH)+4096||scratch>M::LIMIT-sizeof(SOURCE)||
   !authority(t,page,context)||!budget.reserve(sizeof(SOURCE)+scratch,lease_))return false;
  file_=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(file_==INVALID_HANDLE_VALUE){close();return false;}
  F::FILE_WITNESS observed{};P::B header[54]{};
  layout_.length=t.original.length;
  if(!F::capture_witness(file_,P::MAX_FILE,observed)||!F::same_file_witness(t.original,observed)||
   !read_at(0,header,54)||!P::admit_bmp(header,54,observed.length,layout_)||
   page.width!=layout_.width||page.height!=layout_.height){close();return false;}
  page_=page;ready_=true;return true;
 }
 bool ready()const noexcept{return ready_;}
 bool prepare(P::U first,unsigned count,R::BATCH& out) noexcept {
  if(!ready_||!count||count>FART_WIDTHS::MAX_BATCH)return false;
  P::U pixels=RX_DREAM::BYTES(page_)/3;
  if(first>=pixels||count>pixels-first)return false;
  R::BATCH b{};b.page=page_;b.first=first;b.count=count;
  for(unsigned i=0;i<count;++i){
   P::U k=first+i,offset=0;P::B raw[4]{};
   if(!P::pixel_offset(layout_,k%page_.width,k/page_.width,offset)||
    !read_at(offset,raw,layout_.bits/8)||!R::forward({raw[0],raw[1],raw[2],raw[3]},b.records[i])){
    close();return false;
   }
  }
  out=b;return true;
 }
};
inline constexpr bool RELEASE_HOLD=true;
}
