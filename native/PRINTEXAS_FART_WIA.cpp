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
#include <sti.h>
#include "../shared/PRINTEXAS/PRINTEXAS_FART_RX.hpp"
namespace PRINTEXAS::FART_RX {
namespace {
bool copy_bstr(wchar_t (&dst)[ID_CAP],BSTR src) noexcept {
 if(!src)return false;
 const UINT n=SysStringLen(src);
 if(!n||n>=ID_CAP)return false;
 for(UINT i=0;i<n;++i){if(!src[i])return false;dst[i]=src[i];}
 dst[n]=0;return true;
}
HRESULT read_device(IWiaPropertyStorage* storage,DEVICE& d,bool& scanner) noexcept {
 if(!storage)return E_POINTER;
 scanner=false;
 PROPSPEC spec[3]{};
 const PROPID ids[3]={WIA_DIP_DEV_ID,WIA_DIP_DEV_NAME,WIA_DIP_DEV_TYPE};
 PROPVARIANT v[3]{};
 for(unsigned i=0;i<3;++i){spec[i].ulKind=PRSPEC_PROPID;spec[i].propid=ids[i];}
 HRESULT hr=storage->ReadMultiple(3,spec,v);
 if(hr==S_OK){
  if(v[2].vt!=VT_I4)hr=E_UNEXPECTED;
  else {
   scanner=GET_STIDEVICE_TYPE(v[2].lVal)==StiDeviceTypeScanner;
   if(scanner&&(v[0].vt!=VT_BSTR||v[1].vt!=VT_BSTR||
     !copy_bstr(d.id,v[0].bstrVal)||!copy_bstr(d.name,v[1].bstrVal)))hr=E_UNEXPECTED;
  }
 }
 for(unsigned i=0;i<3;++i)PropVariantClear(&v[i]);
 return hr==S_OK?S_OK:FAILED(hr)?hr:E_UNEXPECTED;
}
}
RESULT enumerate(INVENTORY& out) noexcept {
 out.count=0;out.native_error=0;
 if(!out.entries||!out.capacity)return RESULT::HOLD;
 HRESULT hr=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
 if(FAILED(hr)){out.native_error=hr;return RESULT::FAILED;}
 IWiaDevMgr2* mgr=nullptr;
 IEnumWIA_DEV_INFO* items=nullptr;
 RESULT result=RESULT::FAILED;
 hr=CoCreateInstance(CLSID_WiaDevMgr2,nullptr,CLSCTX_LOCAL_SERVER,IID_IWiaDevMgr2,reinterpret_cast<void**>(&mgr));
 if(hr==S_OK&&mgr)hr=mgr->EnumDeviceInfo(WIA_DEVINFO_ENUM_LOCAL,&items);
 else if(SUCCEEDED(hr))hr=E_UNEXPECTED;
 if(hr==S_OK&&!items)hr=E_UNEXPECTED;
 if(hr==S_OK){
  for(;;){
   IWiaPropertyStorage* props=nullptr;ULONG fetched=0;
   hr=items->Next(1,&props,&fetched);
   if(hr==S_FALSE&&!fetched){if(props)props->Release();result=RESULT::COMPLETE;break;}
   if(hr!=S_OK||fetched!=1||!props){if(props)props->Release();if(SUCCEEDED(hr))hr=E_UNEXPECTED;break;}
   DEVICE d{};bool scanner=false;
   hr=read_device(props,d,scanner);props->Release();
   if(FAILED(hr))break;
   if(!scanner)continue;
   if(out.count==out.capacity){result=RESULT::OVERFLOW;break;}
   out.entries[out.count++]=d;
  }
 }
 if(items)items->Release();
 if(mgr)mgr->Release();
 CoUninitialize();
 out.native_error=hr;
 // Partial inventory cannot be used for selection.
 if(result!=RESULT::COMPLETE)out.count=0;
 return result;
}
}
