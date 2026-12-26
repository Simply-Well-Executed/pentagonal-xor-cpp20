// SPDX-License-Identifier: 0BSD
// Explicit local host boundary. No network, CRT I/O, allocation or overwrite.
// Output is a synthetic regression witness, NOT a qualification receipt.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../../shared/sociology/CATS_CRADLE_GOLDENLOCK_R07.hpp"
namespace R=SWE::sociology::CRADLE_R07;
namespace A=R::T;
namespace H=R::C::H;
int wmain(int argc,wchar_t** argv) {
 if(argc!=2||!argv[1]||!argv[1][0])return 1;
 H::PAGE page{},decoded{};char hex[A::text_size+1]{},readback[A::text_size+1]{};
 if(!R::tinystar(page)||!A::hex_page(page,hex)||!A::unhex_page(hex,decoded)||!H::equal(page,decoded))return 2;
 static_assert(A::text_size==8192);
 HANDLE h=CreateFileW(argv[1],GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 3;
 DWORD written=0,read=0;LARGE_INTEGER zero{},size{};
 const bool ok=WriteFile(h,hex,A::text_size,&written,nullptr)&&written==A::text_size&&
 FlushFileBuffers(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==A::text_size&&
 SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&
 ReadFile(h,readback,A::text_size,&read,nullptr)&&read==A::text_size;
 const bool closed=CloseHandle(h)!=0;
 // Partial/failed artifacts are retained for inspection; never silently deleted.
 if(!ok||!closed)return 4;
 for(unsigned i=0;i<A::text_size;++i)if(readback[i]!=hex[i])return 5;
 R::C::State witness{};
 if(!A::unhex_page(readback,decoded)||!H::equal(page,decoded)||!R::admit(decoded,witness))return 6;
 return 0;
}
