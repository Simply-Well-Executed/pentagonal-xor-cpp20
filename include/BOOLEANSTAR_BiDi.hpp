// SPDX-License-Identifier: 0BSD
#pragma once
// Reversible lane permutation, NOT encryption, authentication or SHA.
// Bit i is bit (i%8) of byte (i/8), least-significant bit first.
namespace BOOLEANSTAR::BiDi {
using U64=unsigned long long;
using Byte=unsigned char;
static_assert(sizeof(U64)==8 && static_cast<Byte>(256)==0);
constexpr U64 storage(U64 n) noexcept {return n/8+(n%8!=0);}
template<U64 N> struct Lane {
    static_assert(N>0);
    static constexpr U64 bits=N, bytes=storage(N);
    Byte data[bytes]{};
    constexpr bool canonical() const noexcept {
        if constexpr(N%8!=0)return (data[bytes-1] & (0xffu << (N%8)))==0;
        return true;
    }
    constexpr bool get(U64 i) const noexcept {
        return i<N && ((data[i/8]>>(i%8))&1u)!=0;
    }
    constexpr bool set(U64 i,bool bit) noexcept {
        if(i>=N)return false;
        const unsigned mask=1u<<(i%8);
        data[i/8]=Byte((unsigned(data[i/8])&~mask)|(bit?mask:0u));
        return true;
    }
};
template<U64 N> constexpr bool equal(const Lane<N>& a,const Lane<N>& b) noexcept {
    unsigned diff=0;
    for(U64 i=0;i<Lane<N>::bytes;++i)diff|=a.data[i]^b.data[i];
    return diff==0;
}
// Precondition: n>0, i<n, r<n. Avoid addition overflow.
constexpr U64 advance(U64 i,U64 r,U64 n) noexcept {
    return i>=n-r?i-(n-r):i+r;
}
constexpr U64 retreat(U64 i,U64 r,U64 n) noexcept {
    return i>=r?i-r:n-(r-i);
}
enum class Status : unsigned { invalid, noncanonical, transformed };
enum class Direction : unsigned { tx, rx };
// Output must be a distinct object from both inputs. No allocation or
// implicit truncation; every rejected request leaves output unchanged.
template<U64 N> constexpr Status transform(Direction d,const Lane<N>& input,
    const Lane<N>& key,U64 rotation,Lane<N>& output) noexcept {
    if(&output==&input||&output==&key)return Status::invalid;
    if(d!=Direction::tx&&d!=Direction::rx)return Status::invalid;
    if(!input.canonical()||!key.canonical())return Status::noncanonical;
    const U64 r=rotation%N;
    for(U64 i=0;i<Lane<N>::bytes;++i)output.data[i]=0;
    for(U64 i=0;i<N;++i){
        const U64 j=advance(i,r,N);
        if(d==Direction::tx)output.set(j,input.get(i)!=key.get(i));
        else output.set(i,input.get(j)!=key.get(i));
    }
    return Status::transformed;
}
template<U64 N> constexpr Status TX(const Lane<N>& x,const Lane<N>& key,U64 r,Lane<N>& y) noexcept {
    return transform(Direction::tx,x,key,r,y);
}
template<U64 N> constexpr Status RX(const Lane<N>& y,const Lane<N>& key,U64 r,Lane<N>& x) noexcept {
    return transform(Direction::rx,y,key,r,x);
}
constexpr bool origin_witness() noexcept {
    Lane<8> x{},k{},y{},z{};
    x.data[0]=173;k.data[0]=93;
    return TX(x,k,3,y)==Status::transformed&&y.data[0]==135&&
           RX(y,k,3,z)==Status::transformed&&equal(x,z);
}
static_assert(origin_witness());
}
