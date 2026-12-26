#pragma once
// SPDX-License-Identifier: 0BSD
#include "SLEIGH_R26.hpp"
namespace milletstoned::lot38 {
namespace S=lot37;namespace K=lot28;namespace O=lot26;
using Ratio=S::Ratio;using U=S::U;
enum class Role {blue_shader,gold_processor};
inline constexpr Role CALCI=Role::blue_shader,CALCU=Role::gold_processor;
inline constexpr char NAMES[9][6]={"ZERO","ONE","TWO","THREE","FOUR","FIVE","SIX","SEVEN","EIGHT"};
struct Point {long long x,y;};
struct Trace {Point start{},control{},end{};};
struct BLOB {unsigned id{};char name[6]{};Ratio material{};Trace trace{};};
struct Model {BLOB blobs[9]{};Ratio total{};};
constexpr bool point(Point a,Point b){return a.x==b.x&&a.y==b.y;}
constexpr bool identity(const BLOB& b,unsigned i){
 if(i>=9||b.id!=i)return false;
 for(unsigned j=0;j<6;++j)if(b.name[j]!=NAMES[i][j])return false;
 return true;
}
// Each quadratic Bezier segment is a translated/reflected copy. Coordinates
// use a logical grid, not SI length. The equal material budget is declared.
constexpr bool calci(Ratio unit,Model& out){
 if(!K::positive(unit))return false;
 Model z{};Ratio reduced{};if(!O::reduce(unit,reduced)||!K::multiply(reduced,{9,1},z.total))return false;
 for(unsigned i=0;i<9;++i){
 auto& b=z.blobs[i];b.id=i;b.material=reduced;
 for(unsigned j=0;j<6;++j)b.name[j]=NAMES[i][j];
 const long long x=2LL*i;b.trace={{x,0},{x+1,i%2?-1LL:1LL},{x+2,0}};
 }
 out=z;return true;
}
constexpr bool calcu(Ratio unit,const Model& z){
 if(!K::positive(unit)||!point(z.blobs[0].trace.start,{0,0})||!point(z.blobs[8].trace.end,{18,0}))return false;
 Ratio sum{0,1};
 for(unsigned i=0;i<9;++i){
 const auto& b=z.blobs[i];const auto& t=b.trace;
 if(!identity(b,i)||!O::equal(b.material,unit)||!K::add(sum,b.material,sum))return false;
 if(t.start.x!=2LL*i||t.start.y!=0||t.end.x!=2LL*i+2||t.end.y!=0||
 t.control.x!=2LL*i+1||t.control.y!=(i%2?-1LL:1LL))return false;
 if(i&&!point(z.blobs[i-1].trace.end,t.start))return false;
 }
 return O::equal(sum,z.total);
}
constexpr bool reconcile(Ratio unit,Model& out){Model z{};if(!calci(unit,z)||!calcu(unit,z))return false;out=z;return true;}
struct Step {Model material{};S::Result workload{};};
constexpr bool advance(Ratio unit,const Model& m,const S::State& state,const S::Request& request,Step& out){
 if(!calcu(unit,m))return false;
 Step z{};z.material=m;if(!S::gruvernor(state,request,z.workload)||!calcu(unit,z.material))return false;
 out=z;return true;
}
inline constexpr bool PHYSICAL_QUALIFIED=false,RELEASE_HOLD=true;
static_assert(S::NODES==9&&S::LINKS==8&&CALCI!=CALCU);
}
