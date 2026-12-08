// SPDX-License-Identifier: 0BSD
#pragma once
// Git SHA-1 object identity only; not a modern security signature.
namespace FRESH_GitBlob {
using U32 = unsigned int;
using U64 = unsigned long long;
using Byte = unsigned char;
static_assert(sizeof(U32)==4 && sizeof(U64)==8 && Byte(255)==255);
inline constexpr U64 max_bytes = (~U64(0))/8;
struct Digest { Byte b[20]{}; };
constexpr U32 rol(U32 x, unsigned n) noexcept {
    return (x << n) | (x >> (32-n));
}
struct SHA1 {
    U32 h[5]{0x67452301u,0xefcdab89u,0x98badcfeu,0x10325476u,0xc3d2e1f0u};
    Byte block[64]{};
    U64 total{};
    unsigned used{};
    bool valid{true};
    bool sealed{false};
    constexpr void compress() noexcept {
        U32 w[80]{};
        for(unsigned i=0;i<16;++i)
            for(unsigned j=0;j<4;++j)
                w[i]=(w[i]<<8)|block[4*i+j];
        for(unsigned i=16;i<80;++i)
            w[i]=rol(w[i-3]^w[i-8]^w[i-14]^w[i-16],1);
        U32 a=h[0],b=h[1],c=h[2],d=h[3],e=h[4];
        for(unsigned i=0;i<80;++i) {
            U32 f=0,k=0;
            if(i<20){f=(b&c)|(~b&d);k=0x5a827999u;}
            else if(i<40){f=b^c^d;k=0x6ed9eba1u;}
            else if(i<60){f=(b&c)|(b&d)|(c&d);k=0x8f1bbcdcu;}
            else {f=b^c^d;k=0xca62c1d6u;}
            U32 t=rol(a,5)+f+e+k+w[i];
            e=d;d=c;c=rol(b,30);b=a;a=t;
        }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;
        used=0;
    }
    constexpr void raw(Byte b) noexcept {
        block[used++]=b;
        if(used==64) compress();
    }
    constexpr bool update(const Byte* p,U64 n) noexcept {
        if(!valid||sealed||(!p&&n)||n>max_bytes-total)
            return valid=false;
        for(U64 i=0;i<n;++i) raw(p[i]);
        total+=n;return true;
    }
    constexpr bool finish(Digest& out) noexcept {
        if(!valid||sealed) return false;
        U64 bits=total*8;
        raw(0x80);
        while(used!=56) raw(0);
        for(unsigned i=0;i<8;++i) raw(Byte(bits>>(56-8*i)));
        for(unsigned i=0;i<5;++i)
            for(unsigned j=0;j<4;++j)
                out.b[4*i+j]=Byte(h[i]>>(24-8*j));
        sealed=true;return true;
    }
};
struct Blob {
    SHA1 sha{};
    U64 remaining{};
    bool started{false};
    bool valid{true};
    constexpr bool begin(U64 size) noexcept {
        if(started||!valid) return valid=false;
        started=true;remaining=size;
        Byte digits[20]{};
        unsigned n=0;
        U64 x=size;
        do {digits[n++]=Byte(48+x%10);x/=10;} while(x);
        if(size>max_bytes-(6+n)) return valid=false;
        constexpr Byte prefix[]{98,108,111,98,32};
        if(!sha.update(prefix,5)) return valid=false;
        while(n) if(!sha.update(&digits[--n],1)) return valid=false;
        constexpr Byte zero=0;
        return valid=sha.update(&zero,1);
    }
    constexpr bool update(const Byte* p,U64 n) noexcept {
        if(!started||!valid||n>remaining||!sha.update(p,n))
            return valid=false;
        remaining-=n;return true;
    }
    constexpr bool finish(Digest& out) noexcept {
        if(!started||!valid||remaining) return valid=false;
        return valid=sha.finish(out);
    }
};
constexpr int nibble(char c) noexcept {
    return c>='0'&&c<='9'?c-'0':
           c>='a'&&c<='f'?c-'a'+10:
           c>='A'&&c<='F'?c-'A'+10:-1;
}
// Caller provides explicit length; never scans beyond 40 characters.
constexpr bool matches(const Digest& d,const char* hex,U64 n) noexcept {
    if(!hex||n!=40) return false;
    unsigned diff=0;
    for(unsigned i=0;i<20;++i) {
        int a=nibble(hex[2*i]),b=nibble(hex[2*i+1]);
        if(a<0||b<0) return false;
        diff|=unsigned(d.b[i])^unsigned(a*16+b);
    }
    return diff==0;
}
constexpr bool verify(const Byte* p,U64 n,const char* hex,U64 hn) noexcept {
    Blob b;Digest d;
    return b.begin(n)&&b.update(p,n)&&b.finish(d)&&matches(d,hex,hn);
}
static_assert(verify(nullptr,0,"e69de29bb2d1d6434b8b29ae775ad8c2e48c5391",40));
inline constexpr Byte hello[]{104,101,108,108,111,10};
static_assert(verify(hello,6,"ce013625030ba8dba906f756967f9e9ca394464a",40));
constexpr bool raw_known() noexcept {
    SHA1 s;Digest d;constexpr Byte a[]{97,98,99};
    return s.update(a,3)&&s.finish(d)&&matches(d,"a9993e364706816aba3e25717850c26c9cd0d89d",40);
}
static_assert(raw_known());
constexpr bool streaming() noexcept {
    Blob b;Digest d;
    return b.begin(6)&&b.update(hello,1)&&b.update(hello+1,5)&&
      b.finish(d)&&matches(d,"ce013625030ba8dba906f756967f9e9ca394464a",40);
}
static_assert(streaming());
constexpr bool rejects() noexcept {
    Blob a,b,c,d;Digest out;
    return !a.update(hello,1)&&b.begin(5)&&!b.update(hello,6)&&
      c.begin(6)&&c.update(hello,5)&&!c.finish(out)&&
      !d.begin(max_bytes)&&!verify(hello,6,"bad",3);
}
static_assert(rejects());
} // namespace FRESH_GitBlob
