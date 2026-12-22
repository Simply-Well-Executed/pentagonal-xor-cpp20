// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <wia.h>
#include <oleauto.h>
#include "PRINTEXAS_FART_TRANSFER.hpp"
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
  if(FAILED(hr))return hr;
  BSTR d=SysAllocString(id), n=SysAllocString(name);
  if(!d||!n)hr=E_OUTOFMEMORY;
  else {
   hr=manager->CreateDevice(0,d,&root);
   if(SUCCEEDED(hr))hr=root->FindItemByName(0,n,&item);
  }
  SysFreeString(d);SysFreeString(n);return hr;
 }
};
HRESULT props(IWiaItem2* item,IWiaPropertyStorage** out) noexcept {
 return item->QueryInterface(IID_IWiaPropertyStorage,reinterpret_cast<void**>(out));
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
}
