// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_FART_INTENT.hpp"
namespace F=PRINTEXAS::FART_RX;
// Local filesystem only. No WIA enumeration, device creation or transfer.
// Retain all fixture files, including an intentionally incomplete intent.
int main(){
 wchar_t root[MAX_PATH]{},dir[F::ID_CAP]{},file[F::ID_CAP]{},other[F::ID_CAP]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>=MAX_PATH||n>MAX_PATH-60)return 1;
 for(unsigned i=0;i<n;++i)dir[i]=root[i];
 const wchar_t prefix[]=L"fart-fixture-";for(unsigned i=0;prefix[i];++i)dir[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);F::U64 t=(F::U64(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)dir[n++]=L"0123456789abcdef"[(t>>(60-4*i))&15ULL];
 if(!CreateDirectoryW(dir,nullptr))return 2;
 auto child=[&](wchar_t* out,const wchar_t* leaf){unsigned i=0;for(;dir[i];++i)out[i]=dir[i];out[i++]=L'\\';for(unsigned j=0;leaf[j];++j)out[i++]=leaf[j];out[i]=0;};
 child(file,L"stream.bin");child(other,L"overflow.bin");
 F::BOUNDED_STREAM* s=nullptr;
 if(F::BOUNDED_STREAM::create(file,4,&s)!=S_OK||!s)return 3;
 const unsigned char initial[]={1,2,3,4};ULONG nwrite=0;LARGE_INTEGER offset{};unsigned char observed[4]{};
 bool ok=s->Write(initial,4,&nwrite)==S_OK&&nwrite==4;
 offset.QuadPart=1;const unsigned char patch=9;
 ok=ok&&s->Seek(offset,STREAM_SEEK_SET,nullptr)==S_OK&&s->Write(&patch,1,&nwrite)==S_OK&&nwrite==1;
 offset.QuadPart=0;ULONG got=0;
 ok=ok&&s->Seek(offset,STREAM_SEEK_SET,nullptr)==S_OK&&s->Read(observed,4,&got)==S_OK&&got==4;
 ok=ok&&observed[0]==1&&observed[1]==9&&observed[2]==3&&observed[3]==4;
 offset.QuadPart=5;ok=ok&&FAILED(s->Seek(offset,STREAM_SEEK_SET,nullptr));
 ULARGE_INTEGER size{};size.QuadPart=2;ok=ok&&FAILED(s->SetSize(size));
 F::U64 len=0;ok=ok&&s->seal(len)==S_OK&&len==4&&FAILED(s->Write(&patch,1,&nwrite));
 s->Release();s=nullptr;if(!ok)return 4;
 if(SUCCEEDED(F::BOUNDED_STREAM::create(file,4,&s))||s)return 5;
 if(F::BOUNDED_STREAM::create(other,3,&s)!=S_OK||!s)return 6;
 ok=FAILED(s->Write(initial,4,&nwrite))&&nwrite==0&&FAILED(s->seal(len));
 s->Release();if(!ok)return 7;
 F::DEVICE devices[1]={{L"fixture-id",L"fixture-name"}};
 F::INVENTORY v{devices,1,1,0};F::REQUEST r{devices[0],7,false};
 if(F::publish_intent(dir,v,r,L"item",file,4)!=F::INTENT_STATUS::invalid)return 8;
 r.authorized=true;F::INTENT_WIRE wire{};if(!F::make_intent(v,r,L"item",file,4,wire))return 9;
 if(F::publish_intent(dir,v,r,L"item",file,4)!=F::INTENT_STATUS::observed)return 10;
 if(F::observe_intent(dir,v,r,L"item",file,4)!=F::INTENT_STATUS::observed||
 F::observe_intent(dir,v,r,L"other",file,4)!=F::INTENT_STATUS::conflict||
 F::publish_intent(dir,v,r,L"item",other,4)!=F::INTENT_STATUS::conflict)return 11;
 r.acquisition=8;wchar_t torn[F::ID_CAP]{};
 if(!F::intent_name(dir,r.acquisition,torn))return 12;
 HANDLE h=CreateFileW(torn,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 13;
 DWORD done=0;ok=WriteFile(h,wire.bytes,8,&done,nullptr)&&done==8&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;if(!ok)return 14;
 if(F::observe_intent(dir,v,r,L"item",file,4)==F::INTENT_STATUS::observed||
 F::publish_intent(dir,v,r,L"item",file,4)!=F::INTENT_STATUS::conflict)return 15;
 return 0;
}
