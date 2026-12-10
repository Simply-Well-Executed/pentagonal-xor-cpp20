// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS_WIN64_OVERLAPPED.hpp"
#include <winioctl.h>
namespace W=GLONASS::WIN64;
int main(){
 wchar_t dir[512]{},path[512]{};
 DWORD n=GetTempPathW(512,dir),err{};
 if(!n||n>=512||!GetTempFileNameW(dir,L"g64",0,path))return 1;
 // GetTempFileName creates an empty reservation. Preserve it; use a new sibling.
 unsigned k=0;while(path[k])++k;
 if(k+5>=512)return 2;
 path[k++]=L'.';path[k++]=L'x';path[k++]=L'6';path[k++]=L'4';path[k]=0;
 // Explicit sparse provisioning on a fresh file, before overlapped reopen.
 // Use a separate native handle for setup; never overwrite existing evidence.
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 3;
 DWORD got{};BOOL sparse=DeviceIoControl(h,FSCTL_SET_SPARSE,nullptr,0,nullptr,0,&got,nullptr);
 if(!CloseHandle(h)||!sparse)return 4;
 // The adapter deliberately forbids opening an existing file for writing.
 // Sparse provisioning must be performed inside the adapter on its owned handle.
 // This fixture uses a fresh sibling for the actual adapter exercise.
 if(k+2>=512)return 5;path[k++]=L'b';path[k]=0;
 W::FILE file;
 if(!file.CREATE(path,err))return 6;
 unsigned char data[8]={1,2,3,4,5,6,7,8},scratch[8]{};
 if(file.WRITE(data,W::MAX_OFFSET,8).status!=W::STATUS::INVALID)return 7;
 if(file.WRITE_VERIFY(data,data,8,0,8).status!=W::STATUS::INVALID)return 8;
 if(file.WRITE(data,0,W::TRANSFER_LIMIT+1).status!=W::STATUS::INVALID)return 9;
 auto r=file.WRITE_VERIFY(data,scratch,8,0,8);
 if(r.status!=W::STATUS::VERIFIED||r.awaits_completion||r.awaits_readback||r.awaits_durability)return 10;
 W::U extent{};if(!file.EXTENT(extent,err)||extent!=8)return 11;
 if(!file.CLOSE(err))return 12;
 if(file.CREATE(path,err))return 13;
 if(!file.OPEN_READ(path,err))return 14;
 if(file.WRITE(data,0,8).status!=W::STATUS::INVALID)return 15;
 if(file.READ(scratch,0,8).status!=W::STATUS::COMPLETED)return 16;
 for(unsigned i=0;i<8;++i)if(scratch[i]!=data[i])return 17;
 if(file.READ(scratch,8,8).status==W::STATUS::COMPLETED)return 18;
 if(!file.CLOSE(err))return 19;
 return 0;
}
