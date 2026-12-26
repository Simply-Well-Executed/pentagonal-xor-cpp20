/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Native exact geometry kernel for AEREATH / SLING ENGINE2D3D.
namespace GLONASS::BIOFIZZ::ENGINE2D3D_R01 {
using I=long long;
using U=unsigned long long;
using Z=decltype(sizeof(0));
using B=unsigned char;
static_assert(sizeof(I)==8&&sizeof(U)==8&&sizeof(B)==1);
inline constexpr I extent_max=1024, coord_max=1000000;
enum class Status:U {PASS=0,HOLD=1,REJECTED=2};
struct Factors {I before[5]{},after[5]{};};
struct Order {B axis[5]{};};
struct Delta {I before{},after{},change{};};
struct Witness {
    Delta direct{};
    I term[32]{}; // mask 0 = original; inactive masks zero
    I degree[6]{}; // by number of changed axes
    I stage[6]{}; // stage 0 = original
    I increment[5]{};
};
constexpr bool supported(Z n) noexcept {return n==2||n==3||n==5;}
constexpr bool valid(const Factors& f,Z n) noexcept {
    if(!supported(n))return false;
    for(Z i=0;i<n;++i)
        if(f.before[i]<1||f.before[i]>extent_max||
           f.after[i]<1||f.after[i]>extent_max)return false;
    return true;
}
constexpr bool valid_order(const Order& o,Z n) noexcept {
    if(!supported(n))return false;
    U seen=0;
    for(Z i=0;i<n;++i){
        if(o.axis[i]>=n)return false;
        const U bit=1ULL<<o.axis[i];
        if(seen&bit)return false;
        seen|=bit;
    }
    return seen==((1ULL<<n)-1);
}
constexpr I product(const I* a,Z n) noexcept {
    I p=1;for(Z i=0;i<n;++i)p*=a[i];return p;
}
// Domain proof: each factor <= 2^10, n<=5, every product <= 2^50;
// each signed delta magnitude <=1023. Even 32 absolute terms <=2^55.
// product is an internal helper; public paths validate before arithmetic.
constexpr Status fast(const Factors& f,Z n,Delta& out) noexcept {
    if(!valid(f,n))return Status::REJECTED;
    const I a=product(f.before,n),b=product(f.after,n);
    out={a,b,b-a};return Status::PASS;
}
constexpr Status audit(const Factors& f,Z n,const Order& o,Witness& out) noexcept {
    if(!valid(f,n)||!valid_order(o,n))return Status::REJECTED;
    Witness w{};
    if(fast(f,n,w.direct)!=Status::PASS)return Status::REJECTED;
    const U count=1ULL<<n;
    for(U m=0;m<count;++m){
        I p=1;Z k=0;
        for(Z i=0;i<n;++i){
            if(m&(1ULL<<i)){p*=f.after[i]-f.before[i];++k;}
            else p*=f.before[i];
        }
        w.term[m]=p;w.degree[k]+=p;
    }
    I x[5]{};
    for(Z i=0;i<n;++i)x[i]=f.before[i];
    w.stage[0]=w.direct.before;
    for(Z i=0;i<n;++i){
        const Z a=o.axis[i];
        // One active coordinate; use updated coordinates for the next step.
        I d=f.after[a]-x[a];
        for(Z j=0;j<n;++j)if(j!=a)d*=x[j];
        w.increment[i]=d;x[a]=f.after[a];
        w.stage[i+1]=w.stage[i]+d;
    }
    I sum=0;for(Z k=1;k<=n;++k)sum+=w.degree[k];
    if(w.degree[0]!=w.direct.before||sum!=w.direct.change||
       w.stage[n]!=w.direct.after)return Status::REJECTED;
    out=w;return Status::PASS;
}
inline constexpr Order xyzab{{0,1,2,3,4}};
// Half-open axis-aligned boxes. Coordinates and extents are integer
// lattice ticks; a caller chooses units per axis. No implicit rounding.
struct Box {I origin[3]{},extent[3]{};};
constexpr bool valid_box(const Box& b) noexcept {
    for(Z i=0;i<3;++i){
        if(b.origin[i]<-coord_max||b.origin[i]>coord_max||
           b.extent[i]<1||b.extent[i]>extent_max||
           b.origin[i]>coord_max-b.extent[i])return false;
    }
    return true;
}
constexpr I lo(I a,I b) noexcept {return a<b?a:b;}
constexpr I hi(I a,I b) noexcept {return a>b?a:b;}
constexpr I overlap(const Box& a,const Box& b,Z n) noexcept {
    // Internal helper, called only for validated boxes and n=2/3.
    I v=1;
    for(Z i=0;i<n;++i){
        const I d=lo(a.origin[i]+a.extent[i],b.origin[i]+b.extent[i])-
                  hi(a.origin[i],b.origin[i]);
        if(d<=0)return 0;
        v*=d;
    }
    return v;
}
struct Geometry {
    Delta footprint{},volume{};
    I shared_area{},shared_volume{},changed_area{},changed_volume{};
    I dirty_lo[3]{},dirty_hi[3]{};
};
constexpr Status geometry(const Box& a,const Box& b,Geometry& out) noexcept {
    if(!valid_box(a)||!valid_box(b))return Status::REJECTED;
    Factors f{};for(Z i=0;i<3;++i){f.before[i]=a.extent[i];f.after[i]=b.extent[i];}
    Geometry w{};
    if(fast(f,2,w.footprint)!=Status::PASS||fast(f,3,w.volume)!=Status::PASS)
        return Status::REJECTED;
    w.shared_area=overlap(a,b,2);w.shared_volume=overlap(a,b,3);
    w.changed_area=w.footprint.before+w.footprint.after-2*w.shared_area;
    w.changed_volume=w.volume.before+w.volume.after-2*w.shared_volume;
    for(Z i=0;i<3;++i){
        w.dirty_lo[i]=lo(a.origin[i],b.origin[i]);
        w.dirty_hi[i]=hi(a.origin[i]+a.extent[i],b.origin[i]+b.extent[i]);
    }
    out=w;return Status::PASS;
}
// AEREATH R37 illustrative parcel: 8x8 cells, one-cell setback.
// Neighbor array excludes the edited object. Caller owns stable snapshots.
// HOLD for geometric conflict, REJECTED for malformed input.
// No swept-collision, zoning certification, terrain or Z-CLIP replacement.
constexpr bool parcel_contains(const Box& b,I px,I py) noexcept {
    return b.origin[0]>=px+1&&b.origin[1]>=py+1&&
        b.origin[0]+b.extent[0]<=px+7&&b.origin[1]+b.extent[1]<=py+7;
}
constexpr Status parcel_edit(const Box& a,const Box& b,I px,I py,
    const Box* other,Z n,Geometry& out) noexcept {
    if(!valid_box(a)||!valid_box(b)||px<-coord_max||py<-coord_max||
       px>coord_max-8||py>coord_max-8||n>26||(!other&&n))return Status::REJECTED;
    for(Z i=0;i<n;++i)if(!valid_box(other[i]))return Status::REJECTED;
    if(!parcel_contains(a,px,py)||!parcel_contains(b,px,py))return Status::HOLD;
    for(Z i=0;i<n;++i)
        if(overlap(a,other[i],2)||overlap(b,other[i],2))return Status::HOLD;
    return geometry(a,b,out);
}
constexpr bool arithmetic_fixture() noexcept {
    Factors f{{9,6,4,2,3},{11,9,5,3,2}};
    Witness w{};
    if(audit(f,2,xyzab,w)!=Status::PASS||w.direct.change!=45||
       w.term[1]!=12||w.term[2]!=27||w.term[3]!=6||
       w.stage[1]!=66||w.stage[2]!=99)return false;
    if(audit(f,3,xyzab,w)!=Status::PASS||w.direct.before!=216||
       w.direct.after!=495||w.direct.change!=279||
       w.degree[1]!=210||w.degree[2]!=63||w.degree[3]!=6)return false;
    if(audit(f,5,xyzab,w)!=Status::PASS||w.direct.before!=1296||
       w.direct.after!=2970||w.direct.change!=1674)return false;
    const auto old=w.direct.change;
    if(audit(f,5,Order{{0,1,2,3,3}},w)!=Status::REJECTED||
       w.direct.change!=old)return false;
    f.after[0]=0;
    if(audit(f,5,xyzab,w)!=Status::REJECTED||w.direct.change!=old)return false;
    Factors extreme{{1024,1024,1024,1024,1024},{1,1,1,1,1}};
    if(audit(extreme,5,xyzab,w)!=Status::PASS||w.direct.before!=(1LL<<50)||
       w.direct.after!=1||w.direct.change!=1-(1LL<<50))return false;
    return true;
}
// All 120 orders, split into independent constexpr evaluations by first axis.
template<Z First> constexpr bool orders_fixture() noexcept {
    const Factors f{{9,6,4,2,3},{11,9,5,3,2}};
    Z count=0;
    for(B a=0;a<5;++a)for(B b=0;b<5;++b)
        for(B c=0;c<5;++c)for(B d=0;d<5;++d){
            const Order o{{static_cast<B>(First),a,b,c,d}};
            if(!valid_order(o,5))continue;
            Witness w{};
            if(audit(f,5,o,w)!=Status::PASS||w.direct.change!=1674||
               w.stage[5]!=2970)return false;
            ++count;
        }
    return count==24;
}
constexpr bool geometry_fixture() noexcept {
    const Box a{{2,1,0},{2,2,33}},b{{2,1,0},{4,6,48}},
        touch{{6,1,0},{1,2,33}},conflict{{5,2,50},{1,1,33}},
        moved{{3,1,0},{2,2,33}},raised{{2,1,33},{2,2,33}};
    Geometry w{};
    if(parcel_edit(a,b,0,0,&touch,1,w)!=Status::PASS||
       w.footprint.change!=20||w.volume.change!=1020||
       w.shared_area!=4||w.shared_volume!=132||
       w.changed_area!=20||w.changed_volume!=1020)return false;
    if(parcel_edit(a,b,0,0,&conflict,1,w)!=Status::HOLD||
       w.volume.change!=1020)return false;
    if(geometry(a,moved,w)!=Status::PASS||w.footprint.change||
       w.volume.change||w.changed_area!=4||w.changed_volume!=132||
       w.dirty_lo[0]!=2||w.dirty_hi[0]!=5)return false;
    if(geometry(a,raised,w)!=Status::PASS||w.shared_volume||
       w.changed_volume!=264||w.changed_area)return false;
    auto invalid=b;invalid.extent[2]=-1;
    return geometry(a,invalid,w)==Status::REJECTED&&w.changed_volume==264&&
           parcel_edit(a,b,0,0,nullptr,27,w)==Status::REJECTED;
}
static_assert(arithmetic_fixture());
static_assert(orders_fixture<0>());
static_assert(orders_fixture<1>());
static_assert(orders_fixture<2>());
static_assert(orders_fixture<3>());
static_assert(orders_fixture<4>());
static_assert(geometry_fixture());
} // namespace GLONASS::BIOFIZZ::ENGINE2D3D_R01
