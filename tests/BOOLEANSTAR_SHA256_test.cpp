// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_SHA256.hpp"
namespace B=BOOLEANSTAR::SHA256;
namespace R=JSTAR::IndependentSHA256;
constexpr bool compare(const B::Byte* p,unsigned n,unsigned stride) noexcept {
    B::Stream b;R::Stream r;B::Digest x{},y{};
    for(unsigned pos=0;pos<n;){
        unsigned k=n-pos<stride?n-pos:stride;
        if(!b.update(p+pos,k)||!r.update(p+pos,k))return false;
        pos+=k;
    }
    return b.finish(x)&&r.finish(y)&&R::equal(x,y);
}
constexpr bool padding_cases() noexcept {
    B::Byte p[129]{};
    for(unsigned i=0;i<129;++i)p[i]=B::Byte(i*37u);
    constexpr unsigned lengths[]{0,1,55,56,57,63,64,65,119,120,121,127,128,129};
    for(unsigned n:lengths)if(!compare(p,n,17))return false;
    return true;
}
constexpr bool invalid_cases() noexcept {
    B::Stream a,b,c;B::Digest out{};constexpr B::Byte x[]{1};
    return !a.update(nullptr,1)&&!a.finish(out)&&
           !b.update(x,R::max_bytes+1)&&!b.finish(out)&&
           c.update(nullptr,0)&&c.finish(out)&&!c.finish(out)&&!c.update(x,1);
}
static_assert(invalid_cases());
int main(){
    if(!B::truth_table()||!B::small_kat()||!padding_cases()||!invalid_cases())return 1;
    constexpr B::Byte abc[]{97,98,99};
    B::Stream short_hash;B::Digest d{};
    if(!short_hash.update(abc,3)||!short_hash.finish(d)||
       !R::matches(d,"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"))return 2;
    constexpr char msg[]="abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    B::Byte input[56]{};
    for(unsigned i=0;i<56;++i)input[i]=B::Byte(msg[i]);
    B::Stream mid;
    if(!mid.update(input,55)||!mid.update(input+55,1)||!mid.finish(d)||
       !R::matches(d,"248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1")||
       !compare(input,56,1))return 3;
    B::Byte chunk[1000];for(auto& v:chunk)v=97;
    B::Stream large;R::Stream reference;R::Digest expected{};
    for(unsigned i=0;i<1000;++i)
        if(!large.update(chunk,1000)||!reference.update(chunk,1000))return 4;
    if(!large.finish(d)||!reference.finish(expected)||!R::equal(d,expected)||
       !R::matches(d,"cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0"))return 5;
    B::Byte binary[257];for(unsigned i=0;i<257;++i)binary[i]=B::Byte(i);
    constexpr unsigned strides[]{1,7,16,63,64,65,257};
    for(unsigned n=0;n<=257;++n)
        for(unsigned stride:strides)if(!compare(binary,n,stride))return 6;
    return 0;
}
