// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <winspool.h>
#include "../shared/ALLISEE_LOT21_COORDINATOR.hpp"
namespace GLONASS::ALLISEE::ODBD::LOT20::RAW {
// Explicit host invocation only. Caller serializes service/attempt access.
// The host must persist intent before invoking this function (LOT21).
// No printer discovery, installation, elevation or silent default selection.
static RECEIPT submit(ATTEMPT& attempt,const TARGET& target,const INTENT& intent,
 HANDOFF& handoff,const L::DOCUMENT& document) noexcept {
 RECEIPT r{handoff.request,0,0,RESULT::HOLD};
 if(!attempt.claim(target,intent,handoff,document))return r;
 HANDLE printer=nullptr;
 PRINTER_DEFAULTSW defaults{};defaults.DesiredAccess=PRINTER_ACCESS_USE;
 if(!OpenPrinterW(const_cast<wchar_t*>(target.printer),&printer,&defaults)){
  r.result=RESULT::REJECTED;record(handoff,r);return r;
 }
 wchar_t name[]=L"ALLISEE verified PDF";
 wchar_t datatype[]=L"RAW";
 DOC_INFO_1W info{name,nullptr,datatype};
 const DWORD job=StartDocPrinterW(printer,1,reinterpret_cast<LPBYTE>(&info));
 if(!job){
  // Conservatively treat external submission failure as ambiguous.
  ClosePrinter(printer);r.result=RESULT::UNCERTAIN;record(handoff,r);return r;
 }
 r.job=job;r.result=RESULT::UNCERTAIN;
 DWORD written=0;
 if(StartPagePrinter(printer)){
  const BOOL ok=WritePrinter(printer,const_cast<char*>(document.bytes),static_cast<DWORD>(document.length),&written);
  r.bytes=written<=document.length?written:0;
  if(ok&&written==document.length&&EndPagePrinter(printer)&&EndDocPrinter(printer))
   r.result=RESULT::ACCEPTED;
 }
 // Do not retry, abort or delete implicitly on ambiguous outcome.
 ClosePrinter(printer);
 record(handoff,r);return r;
}
}

namespace GLONASS::ALLISEE::ODBD::LOT21::NATIVE {
struct STORE {
 const wchar_t* dir;
 bool persist_new(const RECORD& r) noexcept {return publish(dir,r)==STATUS::COMMITTED;}
};
struct SENDER {
 W::RECEIPT send(R::ATTEMPT& a,const R::TARGET& t,const R::INTENT& i,W::HANDOFF& h,const L::DOCUMENT& d) noexcept {
  return R::submit(a,t,i,h,d);
 }
};
OUTCOME submit_once(const wchar_t* dir,const R::TARGET& target,const R::INTENT& intent,
 W::HANDOFF& handoff,const L::DOCUMENT& document) noexcept {
 if(!dir||!*dir)return {SUBMISSION::INVALID,{}};
 STORE store{dir};SENDER sender{};
 return execute(store,sender,target,intent,handoff,document);
}
}
