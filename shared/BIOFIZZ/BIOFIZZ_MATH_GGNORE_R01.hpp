/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::BIOFIZZ::MATH_GGNORE_R01 {
using W=long long;using U=unsigned long long;
static_assert(sizeof(W)==8&&sizeof(U)==8);
enum class Face:U { biofizz=1ULL,buf33=2ULL,vec9a=3ULL,sixndy=4ULL,ggnore=5ULL };
struct Point {W x{},y{},z{};};
struct Polygon {Face face{};U count{},vertex[4]{};};
struct Ratio {W n{},d{};};
struct Pyramid {
 W half_side{},height{};Point vertices[5]{};Polygon faces[5]{};
 W base_area{},lateral_face_area_squared{},slant_height_squared{};
 Ratio volume{};U vertex_count{},edge_count{},face_count{};
};
// Chosen right square pyramid: four named lateral faces and GGNORE base.
// Outward winding; all coordinates exact, no square-root approximation.
constexpr bool build(W a,W h,Pyramid& out) noexcept {
 if(a<1LL||a>100LL||h<1LL||h>100LL)return false;
 Pyramid p{};p.half_side=a;p.height=h;
 p.vertices[0]={-a,-a,0LL};p.vertices[1]={a,-a,0LL};
 p.vertices[2]={a,a,0LL};p.vertices[3]={-a,a,0LL};p.vertices[4]={0LL,0LL,h};
 p.faces[0]={Face::biofizz,3ULL,{0ULL,1ULL,4ULL,0ULL}};
 p.faces[1]={Face::buf33,3ULL,{1ULL,2ULL,4ULL,0ULL}};
 p.faces[2]={Face::vec9a,3ULL,{2ULL,3ULL,4ULL,0ULL}};
 p.faces[3]={Face::sixndy,3ULL,{3ULL,0ULL,4ULL,0ULL}};
 p.faces[4]={Face::ggnore,4ULL,{3ULL,2ULL,1ULL,0ULL}};
 p.base_area=4LL*a*a;p.slant_height_squared=a*a+h*h;
 p.lateral_face_area_squared=a*a*p.slant_height_squared;
 p.volume={p.base_area*h,3LL};p.vertex_count=5ULL;p.edge_count=8ULL;p.face_count=5ULL;
 out=p;return true;
}
// Check the closed oriented edge incidence of the supplied topology.
// No claim of metric validation for arbitrary externally modified vertices.
constexpr bool closed_topology(const Pyramid& p) noexcept {
 if(p.vertex_count!=5ULL||p.edge_count!=8ULL||p.face_count!=5ULL)return false;
 U directed[5][5]{};
 for(U i=0ULL;i<5ULL;++i){
  const auto& f=p.faces[i];
  if(U(f.face)!=i+1ULL||f.count!=(i==4ULL?4ULL:3ULL))return false;
  for(U j=0ULL;j<f.count;++j){
   const U u=f.vertex[j],v=f.vertex[(j+1ULL)%f.count];
   if(u>=5ULL||v>=5ULL||u==v||directed[u][v])return false;
   directed[u][v]=1ULL;
   for(U k=0ULL;k<j;++k)if(f.vertex[k]==u)return false;
  }
 }
 U edges=0ULL;
 for(U i=0ULL;i<5ULL;++i)for(U j=i+1ULL;j<5ULL;++j){
  if(directed[i][j]!=directed[j][i])return false;
  edges+=directed[i][j];
 }
 return edges==8ULL;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
