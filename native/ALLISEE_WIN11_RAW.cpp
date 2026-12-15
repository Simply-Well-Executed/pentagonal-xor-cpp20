// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <winspool.h>
#include "../shared/ALLISEE_LOT21_REPLICATED_STORE.hpp"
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
// Legacy single-store entry point retained as a fail-closed boundary;
// switching storage topology cannot grant fresh submission authority.
OUTCOME submit_once(const wchar_t*,const R::TARGET&,const R::INTENT&,
 W::HANDOFF&,const L::DOCUMENT&) noexcept {return {SUBMISSION::HOLD,{}};}
struct REPLICA_BACKEND {
 const MEMBER* members;unsigned count;
 const wchar_t* dir(U node) const noexcept {
  for(unsigned i=0;i<count;++i)if(members[i].node==node)return members[i].directory;
  return nullptr;
 }
 OBSERVED observe(U node,const RECORD& r,KIND k) noexcept {
  return NATIVE::observe(dir(node),r,k);
 }
 REPLICATED_STORE::WRITE publish(U node,const RECORD& r) noexcept {
  const auto status=NATIVE::publish(dir(node),r);
  return status==STATUS::COMMITTED?REPLICATED_STORE::WRITE::NEW:
   status==STATUS::CONFLICT?REPLICATED_STORE::WRITE::EXISTS:REPLICATED_STORE::WRITE::FAILED;
 }
};
template<unsigned N> OUTCOME dispatch_fixed(const MEMBER* members,const R::TARGET& target,
 const R::INTENT& intent,W::HANDOFF& handoff,const L::DOCUMENT& document) noexcept {
 U nodes[N+1]{};
 // Identify actual directory objects, not just distinct path strings.
 // Caller must keep directories and fixed membership stable throughout.
 struct ID {DWORD volume{},hi{},lo{};};
 ID ids[N+1]{};
 for(unsigned i=0;i<=N;++i){
  if(!members[i].node||!members[i].directory||!*members[i].directory)return {SUBMISSION::INVALID,{}};
  HANDLE h=CreateFileW(members[i].directory,FILE_READ_ATTRIBUTES,
   FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS,nullptr);
  if(h==INVALID_HANDLE_VALUE)return {SUBMISSION::HOLD,{}};
  BY_HANDLE_FILE_INFORMATION info{};
  const bool ok=GetFileInformationByHandle(h,&info)!=0;
  const bool closed=CloseHandle(h)!=0;
  if(!ok||!closed||!(info.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY))return {SUBMISSION::HOLD,{}};
  ids[i]={info.dwVolumeSerialNumber,info.nFileIndexHigh,info.nFileIndexLow};
  nodes[i]=members[i].node;
  for(unsigned j=0;j<i;++j)
   if(nodes[i]==nodes[j]||(ids[i].volume==ids[j].volume&&ids[i].hi==ids[j].hi&&ids[i].lo==ids[j].lo))
    return {SUBMISSION::INVALID,{}};
 }
 REPLICA_BACKEND backend{members,N+1};
 REPLICATED_STORE::STORE<N,REPLICA_BACKEND> store(backend,nodes);
 SENDER sender{};return execute(store,sender,target,intent,handoff,document);
}
OUTCOME submit_replicated(const MEMBER* members,unsigned count,const R::TARGET& target,
 const R::INTENT& intent,W::HANDOFF& handoff,const L::DOCUMENT& document) noexcept {
 if(!members)return {SUBMISSION::INVALID,{}};
 switch(count){
 case 2:return dispatch_fixed<1>(members,target,intent,handoff,document);
 case 3:return dispatch_fixed<2>(members,target,intent,handoff,document);
 case 4:return dispatch_fixed<3>(members,target,intent,handoff,document);
 case 5:return dispatch_fixed<4>(members,target,intent,handoff,document);
 case 6:return dispatch_fixed<5>(members,target,intent,handoff,document);
 case 7:return dispatch_fixed<6>(members,target,intent,handoff,document);
 case 8:return dispatch_fixed<7>(members,target,intent,handoff,document);
 case 9:return dispatch_fixed<8>(members,target,intent,handoff,document);
 default:return {SUBMISSION::INVALID,{}};
 }
}
}
