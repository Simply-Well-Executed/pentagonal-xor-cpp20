// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_WIN64_OVERLAPPED.hpp"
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
 W::FILE file;
 if(!file.CREATE(path,err))return 6;
 if(!file.MARK_SPARSE(err))return 4;
 unsigned char data[8]={1,2,3,4,5,6,7,8},scratch[8]{};
 if(file.WRITE(data,W::MAX_OFFSET,8).status!=W::STATUS::INVALID)return 7;
 if(file.WRITE_VERIFY(data,data,8,0,8).status!=W::STATUS::INVALID)return 8;
 if(file.WRITE(data,0,W::TRANSFER_LIMIT+1).status!=W::STATUS::INVALID)return 9;
 auto r=file.WRITE_VERIFY(data,scratch,8,0,8);
 if(r.status!=W::STATUS::VERIFIED||r.awaits_completion||r.awaits_readback||r.awaits_durability)return 10;
 W::U extent{};if(!file.EXTENT(extent,err)||extent!=8)return 11;
 constexpr W::U boundary=4294967296ULL;
 auto cross=file.WRITE_VERIFY(data,scratch,8,boundary-4,8);
 if(cross.status!=W::STATUS::VERIFIED)return 20;
 auto above=file.WRITE_VERIFY(data,scratch,8,boundary+9,8);
 if(above.status!=W::STATUS::VERIFIED)return 21;
 if(!file.EXTENT(extent,err)||extent!=boundary+17)return 22;
 if(!file.CLOSE(err))return 12;
 if(file.CREATE(path,err))return 13;
 if(!file.OPEN_READ(path,err))return 14;
 if(file.WRITE(data,0,8).status!=W::STATUS::INVALID)return 15;
 if(file.READ(scratch,0,8).status!=W::STATUS::COMPLETED)return 16;
 for(unsigned i=0;i<8;++i)if(scratch[i]!=data[i])return 17;
 if(file.READ(scratch,boundary-4,8).status!=W::STATUS::COMPLETED)return 23;
 for(unsigned i=0;i<8;++i)if(scratch[i]!=data[i])return 24;
 if(file.READ(scratch,boundary+9,8).status!=W::STATUS::COMPLETED)return 25;
 for(unsigned i=0;i<8;++i)if(scratch[i]!=data[i])return 26;
 if(file.READ(scratch,boundary+17,8).status==W::STATUS::COMPLETED)return 18;
 if(!file.CLOSE(err))return 19;
 return 0;
}
