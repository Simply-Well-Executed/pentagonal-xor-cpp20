// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_X64_Unwind.hpp"
#include "../include/BOOLEANSTAR_SHA256.hpp"
#include "../include/BOOLEANSTAR_SHA512.hpp"
#include <Windows.h>
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native MSVC x64 required.
#endif
extern "C" bool BSTAR_SHA256_REFERENCE(JSTAR::IndependentSHA256::Stream*,const unsigned char*) noexcept;
extern "C" bool BSTAR_SHA256_CANDIDATE(BOOLEANSTAR::SHA256::Stream*,const unsigned char*) noexcept;
extern "C" bool BSTAR_SHA512_REFERENCE(BOOLEANSTAR::SHA512::Reference*,const unsigned char*) noexcept;
extern "C" bool BSTAR_SHA512_CANDIDATE(BOOLEANSTAR::SHA512::Stream*,const unsigned char*) noexcept;
namespace U=BOOLEANSTAR::Unwind;
constexpr bool fixtures() noexcept {
    constexpr U::Byte small[]{1,5,2,0,5,0x32,1,0x30};
    constexpr U::Byte large[]{1,7,2,0,7,1,32,0};
    constexpr U::Byte wide[]{1,7,3,0,7,0x11,0,0,1,0,0,0};
    constexpr U::Byte chained[]{0x21,0,0,0};
    U::Frame f{};
    return U::parse(small,sizeof(small),f)&&f.allocation==32&&f.push_bytes==8&&f.fixed_delta==40&&
        U::parse(large,sizeof(large),f)&&f.fixed_delta==256&&
        U::parse(wide,sizeof(wide),f)&&f.fixed_delta==65536&&
        !U::parse(chained,sizeof(chained),f)&&!U::parse(large,5,f)&&f.fixed_delta==65536;
}
static_assert(fixtures());
struct Line {
    char data[256]{};DWORD n{};
    void text(const char* p) noexcept {while(*p&&n<sizeof(data))data[n++]=*p++;}
    void number(U::U64 v) noexcept {char d[20];unsigned i=0;do{d[i++]=char('0'+v%10);v/=10;}while(v);while(i&&n<sizeof(data))data[n++]=d[--i];}
    bool emit() noexcept {text("\n");DWORD w=0;return n<sizeof(data)&&WriteFile(GetStdHandle(STD_OUTPUT_HANDLE),data,n,&w,nullptr)&&w==n;}
};
template<class Fn> bool receipt(const char* name,Fn fn) noexcept {
    const DWORD64 pc=reinterpret_cast<DWORD64>(fn);
    DWORD64 base=0;
    const auto rf=RtlLookupFunctionEntry(pc,&base,nullptr);
    // No record is not proof of a leaf frame. Never assign zero by inference.
    if(!rf||!base||pc<base||pc-base!=rf->BeginAddress||
       rf->EndAddress<=rf->BeginAddress||!rf->UnwindData)return false;
    const auto p=reinterpret_cast<const U::Byte*>(base+rf->UnwindData);
    MEMORY_BASIC_INFORMATION m{};
    if(!VirtualQuery(p,&m,sizeof(m))||m.State!=MEM_COMMIT||m.Type!=MEM_IMAGE||
       reinterpret_cast<DWORD64>(m.AllocationBase)!=base||
       (m.Protect&(PAGE_GUARD|PAGE_NOACCESS)))return false;
    const auto start=reinterpret_cast<DWORD64>(m.BaseAddress);
    const auto addr=reinterpret_cast<DWORD64>(p);
    if(addr<start||addr-start>=m.RegionSize)return false;
    U::Frame f{};
    if(!U::parse(p,m.RegionSize-(addr-start),f))return false;
    Line l;l.text("BOOLEANSTAR|FRAME|");l.text(name);l.text("|");
    l.number(rf->BeginAddress);l.text("|");l.number(rf->EndAddress);l.text("|");
    l.number(f.allocation);l.text("|");l.number(f.push_bytes);l.text("|");l.number(f.fixed_delta);
    return l.emit();
}
int main(){
    if(!fixtures())return 1;
    unsigned char block[128];for(unsigned i=0;i<128;++i)block[i]=static_cast<unsigned char>(i*37u);
    JSTAR::IndependentSHA256::Stream a;BOOLEANSTAR::SHA256::Stream b;
    BOOLEANSTAR::SHA512::Reference c;BOOLEANSTAR::SHA512::Stream d;
    JSTAR::IndependentSHA256::Digest x{},y{};BOOLEANSTAR::SHA512::Digest z{},w{};
    if(!BSTAR_SHA256_REFERENCE(&a,block)||!BSTAR_SHA256_CANDIDATE(&b,block)||
       !BSTAR_SHA512_REFERENCE(&c,block)||!BSTAR_SHA512_CANDIDATE(&d,block)||
       !a.finish(x)||!b.finish(y)||!c.finish(z)||!d.finish(w)||
       !JSTAR::IndependentSHA256::equal(x,y)||!BOOLEANSTAR::SHA512::equal(z,w))return 2;
    if(!receipt("SHA256_REFERENCE",&BSTAR_SHA256_REFERENCE)||
       !receipt("SHA256_CANDIDATE",&BSTAR_SHA256_CANDIDATE)||
       !receipt("SHA512_REFERENCE",&BSTAR_SHA512_REFERENCE)||
       !receipt("SHA512_CANDIDATE",&BSTAR_SHA512_CANDIDATE))return 3;
    return 0;
}
