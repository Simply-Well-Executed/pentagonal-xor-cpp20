// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_SHA256.hpp"
#include "../include/BOOLEANSTAR_SHA512.hpp"
#include <Windows.h>
namespace Bench {
using U64=unsigned long long;
using Byte=unsigned char;
namespace R=JSTAR::IndependentSHA256;
namespace B=BOOLEANSTAR::SHA256;
namespace L=BOOLEANSTAR::SHA512;
constexpr unsigned samples=9, repetitions=64, capacity=65536;
static Byte input[capacity]{};
static volatile unsigned witness=0;
struct Line {
    char data[256]{};DWORD n{};
    void ch(char c) noexcept {if(n<sizeof(data))data[n++]=c;}
    void text(const char* p) noexcept {while(*p)ch(*p++);}
    void number(U64 v) noexcept {
        char digits[20];unsigned i=0;
        do{digits[i++]=char('0'+v%10);v/=10;}while(v);
        while(i)ch(digits[--i]);
    }
    bool emit() noexcept {
        ch('\n');DWORD written=0;HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
        return n<sizeof(data)&&h&&h!=INVALID_HANDLE_VALUE&&WriteFile(h,data,n,&written,nullptr)&&written==n;
    }
};
template<class Stream,class Digest>
__declspec(noinline) bool batch(unsigned length,Digest& out) noexcept {
    for(unsigned j=0;j<repetitions;++j){
        // Identical deterministic mutation sequence for both implementations.
        input[0]=Byte(j);
        Stream s;
        if(!s.update(input,length)||!s.finish(out))return false;
        unsigned folded=0;
        for(auto b:out.bytes)folded=(folded*33u)^b;
        witness=witness^folded;
    }
    return true;
}
template<class Stream,class Digest>
bool timed(unsigned length,Digest& out,U64& ticks) noexcept {
    LARGE_INTEGER a{},b{};
    if(!QueryPerformanceCounter(&a)||!batch<Stream>(length,out)||
       !QueryPerformanceCounter(&b)||a.QuadPart<0||b.QuadPart<=a.QuadPart)return false;
    ticks=static_cast<U64>(b.QuadPart)-static_cast<U64>(a.QuadPart);
    return true;
}
template<class Ref,class Candidate,class Digest,class Equal>
bool run(const char* algorithm,unsigned length,Equal eq) noexcept {
    // Check each timed message before any timings, not just final batch digest.
    for(unsigned j=0;j<repetitions;++j){
        input[0]=Byte(j);Ref r;Candidate c;Digest a{},b{};
        if(!r.update(input,length)||!c.update(input,length)||
           !r.finish(a)||!c.finish(b)||!eq(a,b))return false;
    }
    Digest a{},b{};
    if(!batch<Ref>(length,a)||!batch<Candidate>(length,b)||!eq(a,b))return false;
    for(unsigned i=0;i<samples;++i){
        U64 ref=0,candidate=0;
        if(i&1){
            if(!timed<Candidate>(length,b,candidate)||!timed<Ref>(length,a,ref))return false;
        }else{
            if(!timed<Ref>(length,a,ref)||!timed<Candidate>(length,b,candidate))return false;
        }
        if(!eq(a,b))return false;
        Line line;line.text("BOOLEANSTAR|PAIR|");line.text(algorithm);line.ch('|');
        line.number(length);line.ch('|');line.number(i);line.ch('|');
        line.text(i&1?"CANDIDATE_FIRST":"REFERENCE_FIRST");line.ch('|');
        line.number(ref);line.ch('|');line.number(candidate);
        if(!line.emit())return false;
    }
    return true;
}
}
int main(){
    using namespace Bench;
    if(!B::small_kat()||!L::known()||!L::length_test())return 1;
    LARGE_INTEGER f{};if(!QueryPerformanceFrequency(&f)||f.QuadPart<=0)return 2;
    Line meta;meta.text("BOOLEANSTAR|QPC|");meta.number(static_cast<U64>(f.QuadPart));
    meta.ch('|');meta.number(repetitions);meta.ch('|');meta.number(samples);
    meta.ch('|');meta.number(_MSC_VER);meta.ch('|');meta.number(sizeof(void*)*8);
    if(!meta.emit())return 3;
    for(unsigned i=0;i<capacity;++i)input[i]=Byte(i*37u+11u);
    constexpr unsigned sizes[]{64,128,4096,65536};
    for(unsigned n:sizes){
        if(!run<R::Stream,B::Stream,R::Digest>("SHA256",n,R::equal))return 4;
        if(!run<L::Reference,L::Stream,L::Digest>("SHA512",n,L::equal))return 5;
    }
    Line end;end.text("BOOLEANSTAR|BENCHMARK|COMPLETE|72|WITNESS|");end.number(witness);
    return end.emit()?0:6;
}
