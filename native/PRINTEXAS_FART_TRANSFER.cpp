// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <wia.h>
#include <oleauto.h>
#include <propidl.h>
#include "PRINTEXAS_FART_TRANSFER.hpp"
#include "PRINTEXAS_FART_TRANSFER_AUTHORIZED.hpp"
#include "PRINTEXAS_FART_DISPATCH_GUARD.hpp"
namespace PRINTEXAS::FART_RX {
namespace {
struct SESSION {
 bool initialized{}; IWiaDevMgr2* manager{}; IWiaItem2* root{}; IWiaItem2* item{};
 ~SESSION(){if(item)item->Release();if(root)root->Release();if(manager)manager->Release();if(initialized)CoUninitialize();}
 HRESULT open(const wchar_t* id,const wchar_t* name) noexcept {
  if(!valid_id(id)||!valid_id(name))return E_INVALIDARG;
  HRESULT hr=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
  if(FAILED(hr))return hr;
  initialized=true;
  hr=CoCreateInstance(CLSID_WiaDevMgr2,nullptr,CLSCTX_LOCAL_SERVER,IID_IWiaDevMgr2,reinterpret_cast<void**>(&manager));
  if(hr!=S_OK||!manager)return FAILED(hr)?hr:E_UNEXPECTED;
  BSTR d=SysAllocString(id), n=SysAllocString(name);
  if(!d||!n)hr=E_OUTOFMEMORY;
  else {
   hr=manager->CreateDevice(0,d,&root);
   if(hr==S_OK&&root){hr=root->FindItemByName(0,n,&item);if(hr==S_OK&&!item)hr=E_UNEXPECTED;}
   else if(SUCCEEDED(hr))hr=E_UNEXPECTED;
  }
  SysFreeString(d);SysFreeString(n);return hr==S_OK?S_OK:FAILED(hr)?hr:E_UNEXPECTED;
 }
};
HRESULT props(IWiaItem2* item,IWiaPropertyStorage** out) noexcept {
 if(!item||!out)return E_POINTER;*out=nullptr;
 const HRESULT hr=item->QueryInterface(IID_IWiaPropertyStorage,reinterpret_cast<void**>(out));
 if(hr!=S_OK||!*out){if(*out){(*out)->Release();*out=nullptr;}return FAILED(hr)?hr:E_UNEXPECTED;}
 return S_OK;
}
HRESULT write_format(IWiaItem2* item) noexcept {
 IWiaPropertyStorage* s=nullptr;
 HRESULT hr=props(item,&s);
 if(FAILED(hr))return hr;
 PROPSPEC key{};key.ulKind=PRSPEC_PROPID;key.propid=WIA_IPA_FORMAT;
 PROPVARIANT val{};val.vt=VT_CLSID;GUID format=WiaImgFmt_BMP;val.puuid=&format;
 hr=s->WriteMultiple(1,&key,&val,WIA_IPA_FIRST);
 s->Release();return hr;
}
// Single stream only. Retain partial evidence on any failure.
// HGLOBAL stream is intentionally not used: caller-owned file stream.
class CALLBACK final:public IWiaTransferCallback {
 LONG refs_=1;IStream* stream_;bool issued_{};bool cancelled_{};
public:
 explicit CALLBACK(IStream* stream) noexcept:stream_(stream){stream_->AddRef();}
 ~CALLBACK(){stream_->Release();}
 bool issued() const noexcept{return issued_;}
 bool cancelled() const noexcept{return cancelled_;}
 HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid,void** out) override {
  if(!out)return E_POINTER;*out=nullptr;
  if(IsEqualIID(iid,IID_IUnknown)||IsEqualIID(iid,IID_IWiaTransferCallback)){*out=static_cast<IWiaTransferCallback*>(this);AddRef();return S_OK;}return E_NOINTERFACE;
 }
 ULONG STDMETHODCALLTYPE AddRef() override{return static_cast<ULONG>(InterlockedIncrement(&refs_));}
 ULONG STDMETHODCALLTYPE Release() override{return static_cast<ULONG>(InterlockedDecrement(&refs_));}
 HRESULT STDMETHODCALLTYPE TransferCallback(LONG,WiaTransferParams* p) override {
  if(!p)return E_POINTER;
  if(FAILED(p->hrErrorStatus)){cancelled_=true;return S_FALSE;}
  return S_OK;
 }
 HRESULT STDMETHODCALLTYPE GetNextStream(LONG,BSTR,BSTR,IStream** out) override {
  if(!out)return E_POINTER;*out=nullptr;
  if(issued_){cancelled_=true;return E_FAIL;}
  issued_=true;stream_->AddRef();*out=stream_;return S_OK;
 }
};

// Heap-owned callback; duplicated cancellation handle survives retained COM references.
// One stream, one terminal notification, no automatic repeat.
class AUTH_CALLBACK final:public IWiaTransferCallback {
 LONG refs_=1,issued_=0,ended_=0,stopped_=0;
 BOUNDED_STREAM* stream_;HANDLE cancel_;
 void revoke() noexcept {InterlockedExchange(&stopped_,1);stream_->abandon();}
 bool stop() noexcept {
  if(InterlockedCompareExchange(&stopped_,0,0))return true;
  if(WaitForSingleObject(cancel_,0)!=WAIT_TIMEOUT){revoke();return true;}
  return false;
 }
public:
 AUTH_CALLBACK(BOUNDED_STREAM* stream,HANDLE cancel) noexcept:stream_(stream),cancel_(cancel){stream_->AddRef();}
 ~AUTH_CALLBACK(){stream_->Release();CloseHandle(cancel_);}
 bool complete() noexcept {return !stop()&&InterlockedCompareExchange(&issued_,0,0)==1&&InterlockedCompareExchange(&ended_,0,0)==1;}
 HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid,void** out) override{
  if(!out)return E_POINTER;*out=nullptr;
  if(IsEqualIID(iid,IID_IUnknown)||IsEqualIID(iid,IID_IWiaTransferCallback)){*out=static_cast<IWiaTransferCallback*>(this);AddRef();return S_OK;}return E_NOINTERFACE;
 }
 ULONG STDMETHODCALLTYPE AddRef() override{return static_cast<ULONG>(InterlockedIncrement(&refs_));}
 ULONG STDMETHODCALLTYPE Release() override{LONG n=InterlockedDecrement(&refs_);if(!n)delete this;return static_cast<ULONG>(n);}
 HRESULT STDMETHODCALLTYPE TransferCallback(LONG,WiaTransferParams* p) override{
  if(!p){revoke();return E_POINTER;}
  if(stop())return S_FALSE;
  if(FAILED(p->hrErrorStatus)||p->lMessage==WIA_TRANSFER_MSG_NEW_PAGE){revoke();return E_ABORT;}
  if(p->lMessage==WIA_TRANSFER_MSG_END_OF_TRANSFER&&InterlockedIncrement(&ended_)!=1){revoke();return E_ABORT;}
  return S_OK;
 }
 HRESULT STDMETHODCALLTYPE GetNextStream(LONG,BSTR,BSTR,IStream** out) override{
  if(!out){revoke();return E_POINTER;}*out=nullptr;
  if(stop())return S_FALSE;
  if(InterlockedIncrement(&issued_)!=1||InterlockedCompareExchange(&ended_,0,0)){revoke();return E_ABORT;}
  stream_->AddRef();*out=stream_;return S_OK;
 }
};
}
RESULT inspect_item(const wchar_t* device_id,const wchar_t* item_name,ITEM& out) noexcept {
 out={};SESSION s;HRESULT hr=s.open(device_id,item_name);
 if(FAILED(hr)){out.caps.native_error=hr;return RESULT::FAILED;}
 IWiaPropertyStorage* storage=nullptr;hr=props(s.item,&storage);
 if(FAILED(hr)){out.caps.native_error=hr;return RESULT::FAILED;}
 const PROPID ids[]={WIA_IPS_XRES,WIA_IPS_YRES,WIA_IPS_XEXTENT,WIA_IPS_YEXTENT};
 PROPSPEC keys[4]{};PROPVARIANT vals[4]{};
 for(unsigned i=0;i<4;++i){keys[i].ulKind=PRSPEC_PROPID;keys[i].propid=ids[i];}
 hr=storage->ReadMultiple(4,keys,vals);storage->Release();
 unsigned v[4]{};bool ok=hr==S_OK;
 for(unsigned i=0;i<4;++i){
  if(vals[i].vt!=VT_I4||vals[i].lVal<=0)ok=false;
  else v[i]=static_cast<unsigned>(vals[i].lVal);
  PropVariantClear(&vals[i]);
 }
 out.caps.native_error=ok?S_OK:(FAILED(hr)?hr:E_UNEXPECTED);
 if(!ok)return RESULT::FAILED;
 for(unsigned i=0;i<ID_CAP;++i){out.name[i]=item_name[i];if(!item_name[i])break;}
 out.caps={true,STATE::UNKNOWN,v[0],v[1],v[2],v[3],S_OK};
 return RESULT::COMPLETE;
}
// Deliberately fail closed pending a bounded, exclusive-create IStream.
// A provider must never be given an overwrite-capable or unbounded stream.
RECEIPT acquire_bmp(ATTEMPT&,const INVENTORY&,const REQUEST& request,
 const wchar_t*,const wchar_t*) noexcept {
 return {request.acquisition,0,TRANSFER::HOLD,E_NOTIMPL};
}

TERMINAL acquire_authorized(ATTEMPT& attempt,const INVENTORY& inventory,const REQUEST& request,
 const wchar_t* item,const wchar_t* directory,const wchar_t* output,U64 cap,HANDLE cancel_event,CAPTURE_MODE mode) noexcept {
 TERMINAL t{};t.receipt={request.acquisition,0,TRANSFER::HOLD,E_INVALIDARG};
 wchar_t end[ID_CAP]{};
 if((mode!=CAPTURE_MODE::BMP&&mode!=CAPTURE_MODE::PROVIDER_ORIGINAL)||!admit(inventory,request)||!valid_id(item)||!local_path(output)||!terminal_name(directory,request.acquisition,end)||
 !cap||cap>STREAM_LIMIT||!cancel_event||CompareStringOrdinal(end,-1,output,-1,TRUE)==CSTR_EQUAL)return t;
 // No device access unless this invocation creates and observes a fresh intent.
 if(WaitForSingleObject(cancel_event,0)!=WAIT_TIMEOUT)return t;
 DISPATCH_GUARD dispatch;
 const auto admission=dispatch.begin(attempt,inventory,request,item,directory,output,cap,mode);
 if(admission!=INTENT_STATUS::observed){
  t.receipt.native_error=E_ACCESSDENIED;
  // A failed readback may follow durable creation. Never advertise a safe retry.
  if(admission==INTENT_STATUS::uncertain)t.receipt.state=TRANSFER::UNCERTAIN;
  return t;
 }
 auto intent_current=[&]() noexcept {
  return dispatch.check(inventory,request,item,output,cap,mode)==INTENT_STATUS::observed;
 };
 auto finish=[&](TRANSFER state,HRESULT hr) noexcept {
  t.receipt.state=state;t.receipt.native_error=hr;
  if(state!=TRANSFER::COMPLETE){t.original={};t.receipt.bytes=0;}
  if(!intent_current()||
     publish_terminal(directory,inventory,request,item,output,cap,t,mode)!=INTENT_STATUS::observed||
     !intent_current()){
   t.original={};t.receipt={request.acquisition,0,TRANSFER::UNCERTAIN,E_FAIL};
  }
  return t;
 };
 if(WaitForSingleObject(cancel_event,0)!=WAIT_TIMEOUT)return finish(TRANSFER::CANCELLED,E_ABORT);
 if(!intent_current())return finish(TRANSFER::UNCERTAIN,E_ACCESSDENIED);
 SESSION session;HRESULT hr=session.open(request.device.id,item);
 if(hr!=S_OK)return finish(TRANSFER::FAILED,hr);
 LONG flags=0;hr=session.item->GetItemType(&flags);
 if(hr!=S_OK||!(flags&WiaItemTypeTransfer)||(flags&WiaItemTypeFolder))return finish(TRANSFER::FAILED,E_INVALIDARG);
 if(mode==CAPTURE_MODE::BMP){hr=write_format(session.item);if(hr!=S_OK)return finish(TRANSFER::FAILED,hr);}
 IWiaTransfer* transfer=nullptr;
 hr=session.item->QueryInterface(IID_IWiaTransfer,reinterpret_cast<void**>(&transfer));
 if(hr!=S_OK||!transfer){if(transfer)transfer->Release();return finish(TRANSFER::FAILED,FAILED(hr)?hr:E_UNEXPECTED);}
 BOUNDED_STREAM* stream=nullptr;hr=BOUNDED_STREAM::create(output,cap,&stream);
 if(hr!=S_OK||!stream){if(stream){stream->abandon();stream->Release();}transfer->Release();return finish(TRANSFER::FAILED,FAILED(hr)?hr:E_UNEXPECTED);}
 // Stream-level cancellation is independent of callback delivery.
 hr=stream->bind_cancellation(cancel_event);
 if(hr!=S_OK){stream->abandon();stream->Release();transfer->Release();return finish(hr==E_ABORT?TRANSFER::CANCELLED:TRANSFER::FAILED,hr);}
 HANDLE duplicate=nullptr;AUTH_CALLBACK* callback=nullptr;
 if(DuplicateHandle(GetCurrentProcess(),cancel_event,GetCurrentProcess(),&duplicate,SYNCHRONIZE,FALSE,0)){
  try{callback=new AUTH_CALLBACK(stream,duplicate);}catch(...){CloseHandle(duplicate);}
 }
 if(!callback){stream->abandon();stream->Release();transfer->Release();return finish(TRANSFER::FAILED,E_OUTOFMEMORY);}
 if(WaitForSingleObject(cancel_event,0)!=WAIT_TIMEOUT){
  stream->abandon();callback->Release();stream->Release();transfer->Release();return finish(TRANSFER::CANCELLED,E_ABORT);
 }
 // The exact intent stays open across provider calls and terminal publication.
 // If custody is lost, revoke the stream and do not enter Download.
 if(!intent_current()||WaitForSingleObject(cancel_event,0)!=WAIT_TIMEOUT){
  stream->abandon();callback->Release();stream->Release();transfer->Release();
  return finish(TRANSFER::UNCERTAIN,E_ABORT);
 }
 // This call is reachable only from explicit host invocation; never invoked by fixtures.
 hr=transfer->Download(0,callback);
 bool complete=hr==S_OK&&callback->complete();
 transfer->Release();callback->Release();
 if(!complete||WaitForSingleObject(cancel_event,0)!=WAIT_TIMEOUT){stream->abandon();stream->Release();return finish(TRANSFER::UNCERTAIN,hr==S_OK?E_ABORT:hr);}
 hr=stream->seal_original(t.original);if(hr!=S_OK)stream->abandon();stream->Release();
 if(hr!=S_OK||!observe_original(output,cap,t.original))return finish(TRANSFER::UNCERTAIN,FAILED(hr)?hr:E_FAIL);
 DIGEST independent{};U64 count=0;long error=0;
 if(!hash_file_bounded(output,cap,independent,count,error)||count!=t.original.length||!equal_digest(independent,t.original.digest)||
 !observe_original(output,cap,t.original)||WaitForSingleObject(cancel_event,0)!=WAIT_TIMEOUT)
  return finish(TRANSFER::UNCERTAIN,E_FAIL);
 t.receipt.bytes=t.original.length;
 return finish(TRANSFER::COMPLETE,S_OK);
}
TERMINAL acquire_bmp_authorized(ATTEMPT& attempt,const INVENTORY& inventory,const REQUEST& request,
 const wchar_t* item,const wchar_t* directory,const wchar_t* output,U64 cap,HANDLE cancel_event) noexcept {
 return acquire_authorized(attempt,inventory,request,item,directory,output,cap,cancel_event,CAPTURE_MODE::BMP);
}
}
