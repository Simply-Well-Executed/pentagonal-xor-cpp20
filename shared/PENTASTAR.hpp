/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace swe::geometry::pentastar {
using Word=unsigned long long;
struct Polar {Word radius;unsigned turn_num,turn_den;};
struct Edge {unsigned a,b;};
struct Face {unsigned a,b,c;};
struct Star {Polar v[11]{};Edge boundary[10]{},radial[10]{};Face f[10]{};bool valid{};};
constexpr bool radii(Word R,Word r) noexcept {return r&&r<R&&R<=1000000ULL;}
constexpr Star build(Word R=5,Word r=2) noexcept {
 Star s{};if(!radii(R,r))return s;s.v[0]={0,0,1};
 for(unsigned i=0;i<10;++i){
 unsigned a=i+1,b=(i+1)%10+1;
 s.v[a]={i%2?r:R,i,10};s.boundary[i]={a,b};s.radial[i]={0,a};s.f[i]={0,a,b};
 }s.valid=true;return s;
}
constexpr Word area_coefficient(Word R,Word r) noexcept {return radii(R,r)?5ULL*R*r:0ULL;}
struct EdgeSquared {long long a,b;bool valid;};
constexpr EdgeSquared edge_squared(Word R,Word r) noexcept {
 if(!radii(R,r))return {0,0,false};
 return {static_cast<long long>(R*R+r*r),-static_cast<long long>(R*r),true};
}
struct Radical {EdgeSquared radicand;unsigned multiplier;};
constexpr Radical perimeter(Word R,Word r) noexcept {return {edge_squared(R,r),10};}
constexpr bool face_conformance(const Face (&f)[10]) noexcept {
 unsigned mask=0;
 for(unsigned i=0;i<10;++i){
 unsigned v[3]={f[i].a,f[i].b,f[i].c};
 if(v[0]>10||v[1]>10||v[2]>10||v[0]==v[1]||v[1]==v[2]||v[2]==v[0])return false;
 unsigned j=0;while(j<3&&v[j]!=0)++j;if(j==3)return false;
 unsigned a=v[(j+1)%3],b=v[(j+2)%3];
 if(b!=a%10+1)return false;
 unsigned bit=1u<<(a-1);if(mask&bit)return false;mask|=bit;
 }return mask==1023u;
}
constexpr bool incidence(const Star& s) noexcept {
 if(!s.valid||!face_conformance(s.f))return false;
 const auto canonical=build(s.v[1].radius,s.v[2].radius);
 if(!canonical.valid)return false;
 for(unsigned i=0;i<11;++i)
 if(s.v[i].radius!=canonical.v[i].radius||s.v[i].turn_num!=canonical.v[i].turn_num||s.v[i].turn_den!=canonical.v[i].turn_den)return false;
 int chain[11][11]{};
 for(unsigned i=0;i<10;++i){
 if(s.boundary[i].a!=canonical.boundary[i].a||s.boundary[i].b!=canonical.boundary[i].b||
 s.radial[i].a!=canonical.radial[i].a||s.radial[i].b!=canonical.radial[i].b)return false;
 const auto f=s.f[i];unsigned a[3]={f.a,f.b,f.c};
 for(unsigned j=0;j<3;++j){unsigned u=a[j],v=a[(j+1)%3];++chain[u][v];--chain[v][u];}
 }
 for(unsigned u=0;u<11;++u){int sum=0;for(unsigned v=0;v<11;++v){
 int expected=0;if(u&&v){if(v==u%10+1)expected=1;else if(u==v%10+1)expected=-1;}
 if(chain[u][v]!=expected)return false;sum+=chain[u][v];
 }if(sum)return false;}
 return true;
}
static_assert(incidence(build())&&area_coefficient(5,2)==50);
static_assert(edge_squared(5,2).a==29&&edge_squared(5,2).b==-10);
}
