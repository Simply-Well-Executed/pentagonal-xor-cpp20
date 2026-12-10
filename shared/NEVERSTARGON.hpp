// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::PHYSICS_LAB::GEOMTRY {
struct NEVERSTARGON final {
 struct POINT { int x,y,z; };
 struct FACE { unsigned count; unsigned vertex[4]; };
 struct TRIANGLE { unsigned a,b,c,face; };
 inline static constexpr POINT VERTICES[5]={{-1,-1,0},{1,-1,0},{1,1,0},{-1,1,0},{0,0,1}};
 // Outward winding; quadrilateral base retained as one canonical face.
 inline static constexpr FACE FACES[5]={{4,{3,2,1,0}},{3,{0,1,4,0}},{3,{1,2,4,0}},{3,{2,3,4,0}},{3,{3,0,4,0}}};
 inline static constexpr TRIANGLE TRIANGLES[6]={{3,2,1,0},{3,1,0,0},{0,1,4,1},{1,2,4,2},{2,3,4,3},{3,0,4,4}};
 static constexpr int DET(POINT a,POINT b,POINT c) noexcept {
  return a.x*(b.y*c.z-b.z*c.y)-a.y*(b.x*c.z-b.z*c.x)+a.z*(b.x*c.y-b.y*c.x);
 }
 static constexpr int SIX_VOLUME() noexcept {
  int sum=0;for(auto t:TRIANGLES)sum+=DET(VERTICES[t.a],VERTICES[t.b],VERTICES[t.c]);return sum;
 }
 static constexpr bool VALID() noexcept {
  unsigned edges=0;
  for(unsigned a=0;a<5;++a)for(unsigned b=a+1;b<5;++b){
   unsigned forward=0,reverse=0;
   for(auto f:FACES)for(unsigned i=0;i<f.count;++i){
    unsigned x=f.vertex[i],y=f.vertex[(i+1)%f.count];
    if(x==a&&y==b)++forward;if(x==b&&y==a)++reverse;
   }
   if(forward!=reverse||forward>1)return false;
   if(forward)++edges;
  }
  return edges==8&&5-8+5==2&&SIX_VOLUME()==8;
 }
};
static_assert(NEVERSTARGON::VALID());
}
