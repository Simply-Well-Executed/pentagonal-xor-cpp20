// SPDX-License-Identifier: 0BSD
#pragma once
namespace KINGCHARLES {
enum class Witness : unsigned char { unknown, fail, pass };
struct Count { unsigned pass, fail, unknown; };
constexpr Count count(const Witness (&q)[9]) noexcept {
    Count c{};
    for(unsigned i=0;i<9;++i) {
        if(q[i]==Witness::pass) ++c.pass;
        else if(q[i]==Witness::fail) ++c.fail;
        else ++c.unknown;
    }
    return c;
}
// Basis-point input weights must total 10000. Output exact
// rational shares with common denominator 100000000.
struct Crown { unsigned long long n[35]; unsigned long long d; bool valid; };
constexpr Crown hegemony(const unsigned (&w)[35],unsigned seats,
    unsigned dominant,unsigned dial) noexcept {
    Crown out{};
    if(seats<1 || seats>35 || dominant>=seats || dial>10000) return out;
    unsigned long long sum=0;
    for(unsigned i=0;i<35;++i) {
        if(w[i]>10000 || (i>=seats && w[i]!=0)) return out;
        sum+=w[i];
    }
    if(sum!=10000) return out;
    out.d=100000000ULL;
    for(unsigned i=0;i<seats;++i)
        out.n[i]=1ULL*w[i]*(10000-dial)+(i==dominant?10000ULL*dial:0ULL);
    out.valid=true;
    return out;
}
inline constexpr Witness fixture[9]={Witness::pass,Witness::pass,Witness::fail};
static_assert(count(fixture).pass==2 && count(fixture).unknown==6);
inline constexpr unsigned weights[35]={5000,5000};
static_assert(hegemony(weights,2,0,10000).n[0]==100000000ULL);
static_assert(hegemony(weights,2,0,10000).n[1]==0);
// BTC ETH USDT: separate allocation; no national PPP GDP.
// USDT dollar exposure must be grouped with USD in peg stress.
// Native compilation pending. No external runtime dependencies.
}
