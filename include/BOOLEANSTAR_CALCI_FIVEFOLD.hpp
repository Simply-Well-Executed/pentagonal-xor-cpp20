// SPDX-License-Identifier: 0BSD
#pragma once
// Experimental CALCI scalar domain. Exact, bounded, no floating point.
namespace BOOLEANSTAR::CALCI {
using I=long long;using U=unsigned long long;
constexpr I limit=1000000000LL;
constexpr U gcd(U a,U b) noexcept {while(b){U r=a%b;a=b;b=r;}return a;}
constexpr U mag(I a) noexcept {return a<0?U(-(a+1))+1:U(a);}
struct Q {I n{};U d{1};bool valid{true};};
constexpr Q bad() noexcept {return {0,1,false};}
constexpr Q make(I n,U d) noexcept {
    if(!d)return bad();
    U g=gcd(mag(n),d);
    if(g>U(9223372036854775807LL))return bad();
    n/=I(g);d/=g;
    if(mag(n)>U(limit)||d>U(limit))return bad();
    return {n,d,true};
}
constexpr bool valid(Q a) noexcept {
    return a.valid&&a.d&&a.d<=U(limit)&&mag(a.n)<=U(limit)&&gcd(mag(a.n),a.d)==1;
}
constexpr Q add(Q a,Q b) noexcept {
    if(!valid(a)||!valid(b))return bad();
    return make(a.n*I(b.d)+b.n*I(a.d),a.d*b.d);
}
constexpr Q neg(Q a) noexcept {return valid(a)?Q{-a.n,a.d,true}:bad();}
constexpr Q mul(Q a,Q b) noexcept {
    if(!valid(a)||!valid(b))return bad();
    return make(a.n*b.n,a.d*b.d);
}
constexpr Q div(Q a,Q b) noexcept {
    if(!valid(a)||!valid(b)||!b.n)return bad();
    return make(a.n*I(b.d)*(b.n<0?-1:1),a.d*mag(b.n));
}
constexpr bool equal(Q a,Q b) noexcept {return valid(a)&&valid(b)&&a.n==b.n&&a.d==b.d;}
struct Pair {Q a{},b{};};
constexpr bool valid(Pair p) noexcept {return valid(p.a)&&valid(p.b);}
constexpr bool equal(Pair p,Pair q) noexcept {return equal(p.a,q.a)&&equal(p.b,q.b);}
constexpr Pair compose(Pair p,Pair q) noexcept {
    return {add(mul(p.a,q.a),neg(mul(p.b,q.b))),add(mul(p.a,q.b),mul(p.b,q.a))};
}
constexpr Q determinant(Pair p) noexcept {return add(mul(p.a,p.a),mul(p.b,p.b));}
constexpr Pair inverse(Pair p) noexcept {
    auto d=determinant(p);return {div(p.a,d),div(neg(p.b),d)};
}
constexpr Pair identity{{1,1,true},{0,1,true}};
constexpr bool qualified(Pair p) noexcept {
    auto inv=inverse(p);return valid(p)&&valid(inv)&&equal(compose(p,inv),identity)&&equal(compose(inv,p),identity);
}
enum class Status:unsigned {invalid,hold,qualified};
struct Kernel {Pair coefficient{};U ancestry{};unsigned born{};bool founder{};};
constexpr bool active(Kernel k,unsigned year) noexcept {
    if(year<k.born)return false;
    unsigned age=year-k.born;
    return age>=18&&age<100;
}
constexpr Status combine(Kernel a,Kernel b,unsigned year,Kernel& out) noexcept {
    if(!a.ancestry||!b.ancestry||(a.ancestry&b.ancestry)||year==~0u)return Status::invalid;
    if(!active(a,year)||!active(b,year)||!qualified(a.coefficient)||!qualified(b.coefficient))return Status::hold;
    auto p=compose(a.coefficient,b.coefficient);
    if(!qualified(p))return Status::hold;
    out={p,a.ancestry|b.ancestry,year+1,false};return Status::qualified;
}
// 32 independent mature input kernels, five balanced arithmetic levels.
// No temporal shortcut: this is a reduction, not a biological/lineage event.
struct FoldReceipt {Pair result{};U ancestry{};unsigned compositions{},levels{};};
constexpr Status fivefold(const Kernel (&in)[32],unsigned year,FoldReceipt& out) noexcept {
    Pair bank[32]{};U mask=0;
    for(unsigned i=0;i<32;++i){
        if(!in[i].ancestry||(mask&in[i].ancestry))return Status::invalid;
        if(!active(in[i],year)||!qualified(in[i].coefficient))return Status::hold;
        mask|=in[i].ancestry;bank[i]=in[i].coefficient;
    }
    unsigned count=32,ops=0;
    while(count>1){
        for(unsigned i=0;i<count/2;++i){
            auto p=compose(bank[2*i],bank[2*i+1]);if(!qualified(p))return Status::hold;
            bank[i]=p;++ops;
        }count/=2;
    }
    out={bank[0],mask,ops,5};return Status::qualified;
}
}
