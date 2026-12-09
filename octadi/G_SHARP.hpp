// SPDX-License-Identifier: 0BSD
#pragma once

// G/SHARP LADDERDI pass 09/09: independent per-bit complement verification.
// No authentication, encryption, runtime or external dependencies.
// Initial flags are hypotheses, not native qualification receipts.
namespace SWE::OCTADI::G_SHARP {
using U=unsigned;using B=unsigned char;
static_assert(sizeof(U)==4&&B(256)==0);
enum class STRATEGY:U {TOP,BOTTOM,BRIDGE};
constexpr bool transform(STRATEGY s,int v,B& out) noexcept {
    if(v<0||v>255)return false;
    switch(s){
      case STRATEGY::TOP:out=B(0x96^(0x69^v));return true;
      case STRATEGY::BOTTOM:out=B(255-v);return true;
      case STRATEGY::BRIDGE:out=B(v^255);return true;
      default:return false;
    }
}
inline bool TOP = true;
inline bool BOTTOM = true;
inline bool BRIDGE = true;
inline bool CHEEK = true;
inline bool INTEGRITY() noexcept {
    return TOP && BOTTOM && BRIDGE && CHEEK;
}
// CHEEK does not call G, subtract from 255, or XOR with 255.
// Each of eight paired bits must sum to exactly one.
constexpr bool CHECK_CHEEK(int source,int observed) noexcept {
    if(source<0||source>255||observed<0||observed>255)return false;
    U a=static_cast<U>(source),b=static_cast<U>(observed);
    for(U i=0;i<8;++i){
        if(a%2u+b%2u!=1u)return false;
        a/=2u;b/=2u;
    }
    return true;
}
enum class STATE:unsigned char {INVALID,CONTRADICTED,EXACT};
struct RECEIPT {
    STATE state{STATE::INVALID};
    B top{},bottom{},bridge{};
    bool top_match{},bottom_match{},bridge_match{},cheek_match{};
};
constexpr RECEIPT INSPECT(int source,int observed) noexcept {
    RECEIPT r{};
    if(source<0||source>255||observed<0||observed>255)return r;
    r.top_match=transform(STRATEGY::TOP,source,r.top)&&r.top==observed;
    r.bottom_match=transform(STRATEGY::BOTTOM,source,r.bottom)&&r.bottom==observed;
    r.bridge_match=transform(STRATEGY::BRIDGE,source,r.bridge)&&r.bridge==observed;
    r.cheek_match=CHECK_CHEEK(source,observed);
    r.state=r.top_match&&r.bottom_match&&r.bridge_match&&r.cheek_match?
        STATE::EXACT:STATE::CONTRADICTED;
    return r;
}
constexpr bool QUALIFY(int source,int observed) noexcept {
    return INSPECT(source,observed).state==STATE::EXACT;
}
// Explicit cumulative qualification; invalid input does not mutate flags.
// Serialized caller only. No implicit reset after a contradiction.
inline STATE OBSERVE(int source,int observed) noexcept {
    const auto r=INSPECT(source,observed);
    if(r.state==STATE::INVALID)return r.state;
    TOP=TOP&&r.top_match;
    BOTTOM=BOTTOM&&r.bottom_match;
    BRIDGE=BRIDGE&&r.bridge_match;
    CHEEK=CHEEK&&r.cheek_match;
    return r.state;
}
static_assert(QUALIFY(93,162));
static_assert(QUALIFY(219,36)&&!QUALIFY(219,32));
static_assert(QUALIFY(0,255)&&QUALIFY(255,0));
static_assert(!QUALIFY(-1,0)&&!QUALIFY(0,256));
using U64=unsigned long long;
static_assert(sizeof(U64)==8&&B(256)==0);
constexpr bool WIDTH(unsigned n) noexcept{return n>=1&&n<=64;}
constexpr U64 MASK(unsigned n) noexcept{return !WIDTH(n)?0:n==64?~0ULL:(1ULL<<n)-1;}
constexpr bool WORD(U64 x,U64 y,unsigned n) noexcept{
    if(!WIDTH(n)||x>MASK(n)||y>MASK(n))return false;
    for(unsigned i=0;i<n;++i){if(x%2+y%2!=1)return false;x/=2;y/=2;}
    return true;
}
constexpr bool TRANSFORM(U64 x,unsigned n,U64& out) noexcept{
    if(!WIDTH(n)||x>MASK(n))return false;
    U64 y=MASK(n)^x;
    if(!WORD(x,y,n))return false;out=y;return true;
}
static_assert(WORD(0x1234,0xedcb,16)&&WORD(0,~0ULL,64));
// LADDERDI: exact little-endian limbs, no discarded high padding.
template<unsigned N> struct WIDE {static_assert(N>=1&&N<=16);U64 limb[N]{};};
template<unsigned N> constexpr bool WIDE_CHECK(const WIDE<N>& a,const WIDE<N>& b,unsigned bits) noexcept{
    if(bits<=64*(N-1)||bits>64*N)return false;
    for(unsigned i=0;i<N;++i)if(!WORD(a.limb[i],b.limb[i],i+1==N?bits-64*i:64))return false;
    return true;
}
template<unsigned N> constexpr bool LADDERDI(const WIDE<N>& a,unsigned bits,WIDE<N>& out) noexcept{
    if(bits<=64*(N-1)||bits>64*N)return false;
    WIDE<N> b{};
    for(unsigned i=0;i<N;++i)if(!TRANSFORM(a.limb[i],i+1==N?bits-64*i:64,b.limb[i]))return false;
    if(!WIDE_CHECK(a,b,bits))return false;out=b;return true;
}
// TOPAZ: reversible limb-order orientation, canonical value unchanged.
template<unsigned N> struct TOPAZ {WIDE<N> physical{};bool reversed{};};
template<unsigned N> constexpr TOPAZ<N> ORIENT(const WIDE<N>& a,bool reverse) noexcept{
    TOPAZ<N> t{};t.reversed=reverse;
    for(unsigned i=0;i<N;++i)t.physical.limb[i]=a.limb[reverse?N-1-i:i];return t;
}
template<unsigned N> constexpr WIDE<N> UNORIENT(const TOPAZ<N>& t) noexcept{
    return ORIENT(t.physical,t.reversed).physical;
}
// HYDROSPHERE: reciprocal representation, not arithmetic substitution.
struct RATIO {U64 north{},south{};bool folded{},valid{};};
constexpr RATIO FOLD(U64 n,U64 d) noexcept{
    if(!d)return {};
    return n&&d/n>=3?RATIO{d,n,true,true}:RATIO{n,d,false,true};
}
constexpr RATIO UNFOLD(RATIO r) noexcept{
    if(!r.valid||!r.south)return {};
    if(r.folded){
        if(!r.north||r.north/r.south<3)return {};
        return {r.south,r.north,false,true};
    }
    if(r.north&&r.south/r.north>=3)return {};
    return r;
}
static_assert(UNFOLD(FOLD(1,3)).south==3&&!FOLD(1,0).valid);
// CELLULAR_INTEGRITY: exact source snapshot, bound to generation and receipt.
struct KEY {U64 system{},layer{},generation{},receipt{};};
constexpr bool VALID(KEY k) noexcept{return k.system>=1&&k.system<=12&&k.layer>=1&&k.layer<=4094&&k.generation&&k.receipt;}
constexpr bool SAME(KEY a,KEY b) noexcept{return VALID(a)&&VALID(b)&&a.system==b.system&&a.layer==b.layer&&a.generation==b.generation&&a.receipt==b.receipt;}
template<unsigned N> class SNAPSHOT {
    KEY key_{};WIDE<N> source_{};unsigned bits_{};bool present_{};
public:
    constexpr bool bind(KEY k,const WIDE<N>& a,unsigned bits) noexcept{
        WIDE<N> check{};if(present_||!VALID(k)||!LADDERDI(a,bits,check))return false;
        key_=k;source_=a;bits_=bits;present_=true;return true;
    }
    constexpr bool verify(KEY k,const WIDE<N>& observed) const noexcept{
        return present_&&SAME(key_,k)&&WIDE_CHECK(source_,observed,bits_);
    }
};
// THYROID: advisory bounded qualification, no admission or resource mutation.
struct BUDGET {U64 free_units{},credits{},units_per_job{},credits_per_job{};unsigned active{},demand{},target{};};
constexpr unsigned CAPACITY(BUDGET b) noexcept{
    if(b.active>128||b.target>128||!b.units_per_job||!b.credits_per_job)return 0;
    U64 n=128-b.active,u=b.free_units/b.units_per_job,e=b.credits/b.credits_per_job;
    if(u<n)n=u;if(e<n)n=e;if(b.demand<n)n=b.demand;
    unsigned room=b.target>b.active?b.target-b.active:0;if(room<n)n=room;
    return static_cast<unsigned>(n);
}
static_assert(CAPACITY({100,20,2,4,120,100,128})==5);
// G_SHARP/9: integrated transaction; output published only on exact qualification.
inline constexpr unsigned LADDERDI_DEPTH=9;
template<unsigned N> constexpr STATE EXECUTE(KEY k,const WIDE<N>& source,unsigned bits,
    const TOPAZ<N>& observed,BUDGET budget,WIDE<N>& output) noexcept{
    if(!VALID(k)||!CAPACITY(budget))return STATE::INVALID;
    SNAPSHOT<N> snapshot{};
    if(!snapshot.bind(k,source,bits))return STATE::INVALID;
    auto canonical=UNORIENT(observed);
    if(!snapshot.verify(k,canonical))return STATE::CONTRADICTED;
    WIDE<N> expected{};
    if(!LADDERDI(source,bits,expected))return STATE::CONTRADICTED;
    for(unsigned i=0;i<N;++i)if(expected.limb[i]!=canonical.limb[i])return STATE::CONTRADICTED;
    output=canonical;return STATE::EXACT;
}

// Migration: canonical record protocol absorbed without changing the fold.
struct RECORD {const char* data{};U size{};};
struct RESULT {U folds[8]{};U total{};U transformations{};bool valid{};};
constexpr bool shape(RECORD r) noexcept {
    if(!r.data||!r.size||r.size>1024)return false;
    U field=0,start=0;
    for(U i=0;i<=r.size;++i){
        if(i<r.size&&static_cast<B>(r.data[i])>=128)return false;
        if(i<r.size&&r.data[i]!='|')continue;
        if(i==start||field>=8)return false;
        if(field==4){
            const char* p=r.data+start;U n=i-start;
            if(!((n==5&&p[0]=='S'&&p[1]=='H'&&p[2]=='O'&&p[3]=='R'&&p[4]=='T')||
                 (n==4&&p[0]=='L'&&p[1]=='O'&&p[2]=='N'&&p[3]=='G')))return false;
        }
        ++field;start=i+1;
    }
    return field==8;
}
constexpr bool parse(const char* data,U size,RECORD (&rows)[9]) noexcept {
    if(!data||!size||size>9216)return false;
    U count=0,start=0;
    for(U i=0;i<=size;++i){
        if(i<size&&data[i]!='\n')continue;
        if(i==size&&start==size)break;
        if(count==9)return false;
        U end=i;if(end>start&&data[end-1]=='\r')--end;
        RECORD r{data+start,end-start};if(!shape(r))return false;
        rows[count++]=r;start=i+1;
    }
    return count==9;
}

inline constexpr STRATEGY LAYOUT[8][3]={
    {STRATEGY::TOP,STRATEGY::BOTTOM,STRATEGY::BRIDGE},{STRATEGY::BOTTOM,STRATEGY::TOP,STRATEGY::BRIDGE},
    {STRATEGY::TOP,STRATEGY::BOTTOM,STRATEGY::BRIDGE},{STRATEGY::TOP,STRATEGY::BRIDGE,STRATEGY::BOTTOM},{STRATEGY::BOTTOM,STRATEGY::TOP,STRATEGY::BRIDGE},
    {STRATEGY::BOTTOM,STRATEGY::BRIDGE,STRATEGY::TOP},{STRATEGY::BRIDGE,STRATEGY::TOP,STRATEGY::BOTTOM},{STRATEGY::BRIDGE,STRATEGY::BOTTOM,STRATEGY::TOP}};
constexpr U mix(U a,U b) noexcept{return (a^b)*16777619u;}
constexpr bool canary() noexcept {
    B a{},b{};return transform(STRATEGY::TOP,0xdb,a)&&transform(STRATEGY::TOP,0xdf,b)&&a!=b&&(0x24|a)==(0x24|b);
}
constexpr RESULT inspect(const RECORD (&rows)[9]) noexcept {
    for(auto r:rows)if(!shape(r))return {};
    if(!canary())return {};
    RESULT out{};out.total=2166136261u;
    for(U i=0;i<8;++i){
        U fold=2166136261u;
        for(U lap=0;lap<255;++lap){
            auto r=rows[lap%9];
            for(U j=0;j<r.size;++j){
                B byte=static_cast<B>(r.data[j]);
                for(U k=0;k<(i<2?2u:3u);++k){
                    B b{};if(!transform(LAYOUT[i][k],byte,b)||!QUALIFY(byte,b)||
                        (0x69^(0x96^b))!=byte)return {};
                    fold=mix(fold,b);++out.transformations;
                }
            }
        }
        out.folds[i]=fold;out.total=mix(out.total,fold);
    }
    out.valid=true;return out;
}
static_assert(canary());
}
