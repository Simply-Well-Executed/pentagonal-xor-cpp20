// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_SHA256.hpp"
#include "../include/BOOLEANSTAR_SHA512.hpp"
namespace B=BOOLEANSTAR::SHA512;
namespace T=BOOLEANSTAR::Topology;
constexpr bool locality() noexcept {
    constexpr unsigned long long x=0x12345678abcdef01ull,y=0xfedcba9876543210ull,z=0x55aa55aa00ff00ffull;
    return T::CH(x,y,z)==((static_cast<unsigned long long>(T::CH(static_cast<unsigned>(x>>32),static_cast<unsigned>(y>>32),static_cast<unsigned>(z>>32)))<<32)|T::CH(static_cast<unsigned>(x),static_cast<unsigned>(y),static_cast<unsigned>(z))) &&
           T::MAJ(x,y,z)==((static_cast<unsigned long long>(T::MAJ(static_cast<unsigned>(x>>32),static_cast<unsigned>(y>>32),static_cast<unsigned>(z>>32)))<<32)|T::MAJ(static_cast<unsigned>(x),static_cast<unsigned>(y),static_cast<unsigned>(z)));
}
static_assert(locality());
bool compare(const B::Byte* data,unsigned n,unsigned stride) noexcept {
    B::Stream a;B::Reference b;B::Digest x{},y{};
    for(unsigned i=0;i<n;){unsigned k=n-i<stride?n-i:stride;if(!a.update(data+i,k)||!b.update(data+i,k))return false;i+=k;}
    return a.finish(x)&&b.finish(y)&&B::equal(x,y);
}
int main(){
    if(!B::known()||!B::length_test()||!locality())return 1;
    B::Byte binary[257];for(unsigned i=0;i<257;++i)binary[i]=B::Byte(i);
    constexpr unsigned strides[]{1,7,16,63,64,65,127,128,129,257};
    for(unsigned n=0;n<=257;++n)for(unsigned stride:strides)if(!compare(binary,n,stride))return 2;
    B::Stream a;B::Reference b;B::Digest x{},y{};
    B::Byte chunk[1000];for(auto& c:chunk)c=97;
    for(unsigned i=0;i<1000;++i)if(!a.update(chunk,1000)||!b.update(chunk,1000))return 3;
    if(!a.finish(x)||!b.finish(y)||!B::equal(x,y)||!B::matches(x,"e718483d0ce769644e2e42c7bc15b4638e1f98b13b2044285632a803afa973ebde0ff244877ea60a4cb0432ce577c31beb009c5c2c49aa2e4eadb217ad8cc09b"))return 4;
    B::Stream bad;if(bad.update(nullptr,1)||bad.finish(x)||a.finish(x)||a.update(chunk,1))return 5;
    constexpr char message[]="abcdefghbcdefghicdefghijdefghijkefghijklfghijklmghijklmnhijklmnoijklmnopjklmnopqklmnopqrlmnopqrsmnopqrstnopqrstu";
    B::Byte bytes[112];for(unsigned i=0;i<112;++i)bytes[i]=B::Byte(message[i]);
    B::Stream long_kat;
    if(!long_kat.update(bytes,112)||!long_kat.finish(x)||!B::matches(x,"8e959b75dae313da8cf4f72814fc143f8f7779c6eb9f7fa17299aeadb6889018501d289e4900f7e4331b99dec4b5433ac7d329eeb6dd26545e96e55b874be909")||!compare(bytes,112,7))return 6;
    return 0;
}
