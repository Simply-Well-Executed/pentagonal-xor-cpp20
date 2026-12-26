// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_FART_TRANSFER_AUTHORIZED.hpp"
namespace F=PRINTEXAS::FART_RX;
// No authorized acquisition API invocation, COM device enumeration or hardware.
int main(){
 wchar_t root[MAX_PATH]{},dir[F::ID_CAP]{},file[F::ID_CAP]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>=MAX_PATH||n>MAX_PATH-70)return 1;
 for(unsigned i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"fart-terminal-";for(unsigned i=0;prefix[i];++i)dir[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);F::U64 stamp=(F::U64(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 if(!CreateDirectoryW(dir,nullptr))return 2;
 for(unsigned i=0;i<n;++i)file[i]=dir[i];
 const wchar_t suffix[]=L"\\original.bin";for(unsigned i=0;suffix[i];++i)file[n++]=suffix[i];
 F::DEVICE devices[1]={{L"fixture-id",L"fixture-name"}};
 F::INVENTORY v{devices,1,1,0};F::REQUEST r{devices[0],11,true};
 if(F::publish_intent(dir,v,r,L"item",file,3)!=F::INTENT_STATUS::observed)return 3;
 F::TERMINAL result{};result.receipt.acquisition=99;
 if(F::recover_terminal(dir,v,r,L"item",file,3,result)!=F::INTENT_STATUS::uncertain||result.receipt.acquisition!=99)return 4;
 F::BOUNDED_STREAM* s=nullptr;if(F::BOUNDED_STREAM::create(file,3,&s)!=S_OK||!s)return 5;
 const unsigned char abc[]={0x61,0x62,0x63};ULONG done=0;F::TERMINAL t{};
 bool ok=s->Write(abc,3,&done)==S_OK&&done==3&&s->seal_original(t.original)==S_OK&&FAILED(s->Write(abc,1,&done));
 s->Release();if(!ok)return 6;
 const F::DIGEST expected={{0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad}};
 if(!F::equal_digest(expected,t.original.digest)||!F::observe_original(file,3,t.original))return 7;
 F::DIGEST independent{};F::U64 count=0;long error=0;
 if(!F::hash_file(file,independent,count,error)||count!=3||!F::equal_digest(expected,independent))return 8;
 t.receipt={11,3,F::TRANSFER::COMPLETE,0};
 F::INTENT_WIRE intent{};F::TERMINAL_WIRE terminal{};
 if(!F::make_intent(v,r,L"item",file,3,intent)||!F::terminal_encode(intent,t,terminal))return 9;
 for(unsigned i=0;i<F::TERMINAL_SIZE;++i){auto bad=terminal;bad.bytes[i]^=1;if(F::terminal_decode(intent,bad,result))return 10;}
 if(F::publish_terminal(dir,v,r,L"item",file,3,t)!=F::INTENT_STATUS::observed||
 F::recover_terminal(dir,v,r,L"item",file,3,result)!=F::INTENT_STATUS::observed||
 !F::same_file_witness(result.original,t.original))return 11;
 if(F::publish_terminal(dir,v,r,L"item",file,3,t)!=F::INTENT_STATUS::conflict)return 12;
 auto wrong=t.original;wrong.digest.value[0]^=1;if(F::observe_original(file,3,wrong))return 13;
 r.acquisition=12;if(F::publish_intent(dir,v,r,L"item",file,3)!=F::INTENT_STATUS::observed)return 14;
 F::TERMINAL cancelled{};cancelled.receipt={12,0,F::TRANSFER::CANCELLED,E_ABORT};
 if(F::publish_terminal(dir,v,r,L"item",file,3,cancelled)!=F::INTENT_STATUS::observed||
 F::recover_terminal(dir,v,r,L"item",file,3,result)!=F::INTENT_STATUS::observed||result.receipt.state!=F::TRANSFER::CANCELLED)return 15;
 // Provider-original mode is bound to a distinct canonical intent digest.
 r.acquisition=13;const auto mode=F::CAPTURE_MODE::PROVIDER_ORIGINAL;
 if(F::publish_intent(dir,v,r,L"item",file,3,mode)!=F::INTENT_STATUS::observed)return 16;
 if(F::observe_intent(dir,v,r,L"item",file,3,F::CAPTURE_MODE::BMP)==F::INTENT_STATUS::observed)return 17;
 cancelled.receipt.acquisition=13;
 if(F::publish_terminal(dir,v,r,L"item",file,3,cancelled,mode)!=F::INTENT_STATUS::observed||
 F::recover_terminal(dir,v,r,L"item",file,3,result,mode)!=F::INTENT_STATUS::observed||
 F::recover_terminal(dir,v,r,L"item",file,3,result,F::CAPTURE_MODE::BMP)==F::INTENT_STATUS::observed)return 18;
 count=99;if(F::hash_file_bounded(file,2,independent,count,error)||count!=99)return 19;
 if(!F::hash_file_bounded(file,3,independent,count,error)||count!=3||!F::equal_digest(expected,independent))return 20;
 // Simulate a retained provider reference after cancellation.
 wchar_t abandoned[F::ID_CAP]{};unsigned j=0;for(;dir[j];++j)abandoned[j]=dir[j];
 const wchar_t leaf[]=L"\\abandoned.bin";for(unsigned k=0;leaf[k];++k)abandoned[j++]=leaf[k];
 if(F::BOUNDED_STREAM::create(abandoned,3,&s)!=S_OK||!s)return 21;
 s->AddRef();IStream* retained=s;ok=s->Write(abc,1,&done)==S_OK;s->abandon();s->Release();
 ok=ok&&FAILED(retained->Write(abc,1,&done));retained->Release();
 count=0;if(!ok||!F::hash_file_bounded(abandoned,3,independent,count,error)||count!=1)return 22;
 // Independent Win32 share-mode probes, no actual file mutation.
 // The original must stay open during terminal custody observation.
 {
  F::TERMINAL_ORIGINAL_GUARD guard;
  auto altered=t.original;altered.digest.value[0]^=1;
  if(guard.hold(file,3,altered)||!guard.hold(file,3,t.original))return 23;
  HANDLE writer=CreateFileW(file,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
   nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(writer!=INVALID_HANDLE_VALUE){CloseHandle(writer);return 24;}
  if(GetLastError()!=ERROR_SHARING_VIOLATION)return 25;
  HANDLE deleter=CreateFileW(file,DELETE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
   nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(deleter!=INVALID_HANDLE_VALUE){CloseHandle(deleter);return 26;}
  if(GetLastError()!=ERROR_SHARING_VIOLATION)return 27;
  F::REQUEST original_request{devices[0],11,true};
  if(F::recover_terminal(dir,v,original_request,L"item",file,3,result)!=F::INTENT_STATUS::observed||
     !F::same_file_witness(result.original,t.original))return 28;
 }
 // The guard is deliberately scoped, not a claim of permanent immutability.
 HANDLE probe=CreateFileW(file,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(probe==INVALID_HANDLE_VALUE)return 29;
 if(!CloseHandle(probe)||!F::observe_original(file,3,t.original))return 30;
 // Independent cancellation event: no callback invocation or hardware.
 wchar_t direct[F::ID_CAP]{};j=0;for(;dir[j];++j)direct[j]=dir[j];
 const wchar_t direct_leaf[]=L"\\direct-cancel.bin";for(unsigned k=0;direct_leaf[k];++k)direct[j++]=direct_leaf[k];
 HANDLE event=CreateEventW(nullptr,TRUE,FALSE,nullptr);
 if(!event)return 31;
 if(F::BOUNDED_STREAM::create(direct,3,&s)!=S_OK||!s){CloseHandle(event);return 32;}
 ok=s->bind_cancellation(event)==S_OK&&FAILED(s->bind_cancellation(event))&&s->Write(abc,1,&done)==S_OK&&done==1;
 s->AddRef();retained=s;s->Release();
 ok=ok&&SetEvent(event)!=0;CloseHandle(event);
 // The provider's retained reference still sees cancellation after the
 // caller closes its event handle. No callback is required.
 done=99;ok=ok&&FAILED(retained->Write(abc+1,2,&done))&&done==0;
 F::FILE_WITNESS unchanged{};unchanged.length=99;
 ok=ok&&FAILED(s->seal_original(unchanged))&&unchanged.length==99;
 retained->Release();
 count=0;if(!ok||!F::hash_file_bounded(direct,3,independent,count,error)||count!=1)return 33;
 const F::DIGEST single_a={{0xca,0x97,0x81,0x12,0xca,0x1b,0xbd,0xca,0xfa,0xc2,0x31,0xb3,0x9a,0x23,0xdc,0x4d,0xa7,0x86,0xef,0xf8,0x14,0x7c,0x4e,0x72,0xb9,0x80,0x77,0x85,0xaf,0xee,0x48,0xbb}};
 if(!F::equal_digest(single_a,independent))return 34;
 // Intent custody: a competing writer must block terminal creation.
 r.acquisition=14;cancelled.receipt.acquisition=14;
 if(F::publish_intent(dir,v,r,L"item",file,3)!=F::INTENT_STATUS::observed)return 35;
 wchar_t ip[F::ID_CAP]{},ep[F::ID_CAP]{};
 if(!F::intent_name(dir,14,ip)||!F::terminal_name(dir,14,ep))return 36;
 HANDLE competing=CreateFileW(ip,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(competing==INVALID_HANDLE_VALUE)return 37;
 const auto blocked=F::publish_terminal(dir,v,r,L"item",file,3,cancelled);
 const bool closed=CloseHandle(competing)!=0;
 if(!closed||blocked!=F::INTENT_STATUS::uncertain)return 38;
 if(GetFileAttributesW(ep)!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)return 39;
 F::INTENT_WIRE exact{},wrong_intent{};
 if(!F::make_intent(v,r,L"item",file,3,exact)||!F::make_intent(v,r,L"other",file,3,wrong_intent))return 40;
 {
  F::INTENT_GUARD guard;
  if(guard.hold(ip,wrong_intent)!=F::INTENT_STATUS::conflict||
     guard.hold(ip,exact)!=F::INTENT_STATUS::observed||
     guard.check(wrong_intent)!=F::INTENT_STATUS::conflict)return 41;
  HANDLE deleter=CreateFileW(ip,DELETE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
   nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
  if(deleter!=INVALID_HANDLE_VALUE){CloseHandle(deleter);return 42;}
  if(GetLastError()!=ERROR_SHARING_VIOLATION)return 43;
  if(F::publish_terminal(dir,v,r,L"item",file,3,cancelled)!=F::INTENT_STATUS::observed||
     F::recover_terminal(dir,v,r,L"item",file,3,result)!=F::INTENT_STATUS::observed||
     result.receipt.acquisition!=14||result.receipt.state!=F::TRANSFER::CANCELLED||
     guard.check(exact)!=F::INTENT_STATUS::observed)return 44;
 }
 // A writer on the already-published terminal also prevents recovery;
 // no output receipt is replaced on uncertain observation.
 competing=CreateFileW(ep,GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
  nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(competing==INVALID_HANDLE_VALUE)return 45;
 result.receipt.acquisition=99;
 const auto uncertain=F::recover_terminal(dir,v,r,L"item",file,3,result);
 if(!CloseHandle(competing)||uncertain!=F::INTENT_STATUS::uncertain||result.receipt.acquisition!=99)return 46;
 if(F::recover_terminal(dir,v,r,L"item",file,3,result)!=F::INTENT_STATUS::observed||
    result.receipt.acquisition!=14)return 47;
 return 0;
}
