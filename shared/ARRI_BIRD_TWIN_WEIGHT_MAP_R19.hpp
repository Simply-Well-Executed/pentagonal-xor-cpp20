/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_BIRD_CHILD_MAP_R18.hpp"
// Abstract weighted curve model. No physical, genetic or clinical inference.
namespace SWE::ARRI_BIRD_TWIN_WEIGHT_MAP_R19 {
namespace R=ARRI_BIRD_CHILD_MAP_R18;
using I=R::I;using U=R::U;using Result=R::Result;using Scalar=R::Scalar;
inline constexpr unsigned capacity=64,none=capacity,max_depth=5;
enum class Kind:unsigned {EMPTY,MAP,ROOT,CHILD};
struct Record {
 Kind kind{};U source{};I weight{};U height{};
 unsigned parent=none,slot{},depth{},address{},first=none;
};
struct Map {unsigned count{};Record record[capacity]{};};
constexpr bool blank_fields(const Record& r) noexcept {
 return !r.weight&&!r.height&&r.parent==none&&!r.slot&&!r.depth&&!r.address&&r.first==none;
}
constexpr bool weight_valid(I w) noexcept {return w&&w>=-1000&&w<=1000;}
constexpr bool height_valid(U h) noexcept {return h&&h<=1000;}
constexpr bool valid(const Map& m) noexcept {
 if(m.count<4||m.count>capacity||(m.count&1u))return false;
 const auto& header=m.record[0];const auto& root=m.record[1];
 if(header.kind!=Kind::MAP||!header.source||!blank_fields(header))return false;
 if(root.kind!=Kind::ROOT||root.source||root.weight||root.height||
 root.parent!=none||root.slot||root.depth||root.address||root.first!=2)return false;
 for(unsigned i=1;i<m.count;++i){
  const auto& c=m.record[i];
  if(i>1){
   if(c.kind!=Kind::CHILD||c.source||!weight_valid(c.weight)||!height_valid(c.height)||
    c.parent<1||c.parent>=i||c.slot>1)return false;
   const auto& p=m.record[c.parent];
   if(p.first==none||p.first<=c.parent||p.first>=m.count-1||
    p.first+c.slot!=i||p.depth>=max_depth||
    c.depth!=p.depth+1||c.address!=2*p.address+c.slot||
    c.height!=m.record[p.first].height)return false;
  }
  if(c.first!=none){
   if(c.depth>=max_depth||c.first<=i||c.first>=m.count-1)return false;
   for(unsigned j=0;j<2;++j){
    const auto& child=m.record[c.first+j];
    if(child.parent!=i||child.slot!=j)return false;
   }
  }
 }
 for(unsigned i=m.count;i<capacity;++i)
  if(m.record[i].kind!=Kind::EMPTY||m.record[i].source||!blank_fields(m.record[i]))return false;
 return true;
}
// Physical index 0 is the MAP record; R18 tree IDs translate by +1.
// Height is a shared positive domain scale, weight a signed curve coefficient.
constexpr bool initialize(U source,U height,I left_weight,I right_weight,Map& out) noexcept {
 if(!source||!height_valid(height)||!weight_valid(left_weight)||!weight_valid(right_weight))return false;
 Map z{};z.count=4;z.record[0].kind=Kind::MAP;z.record[0].source=source;
 z.record[1].kind=Kind::ROOT;z.record[1].first=2;
 z.record[2]={Kind::CHILD,0,left_weight,height,1,0,1,0,none};
 z.record[3]={Kind::CHILD,0,right_weight,height,1,1,1,1,none};
 if(!valid(z))return false;
 out=z;return true;
}
constexpr Result children(Map& m,unsigned index,U height,I left_weight,I right_weight) noexcept {
 if(!valid(m)||index<1||index>=m.count||!height_valid(height)||
 !weight_valid(left_weight)||!weight_valid(right_weight))return Result::REJECTED;
 const auto& p=m.record[index];
 if(p.first!=none||p.depth>=max_depth||m.count>capacity-2)return Result::HOLD;
 Map z=m;const unsigned k=z.count;z.record[index].first=k;
 z.record[k]={Kind::CHILD,0,left_weight,height,index,0,p.depth+1,2*p.address,none};
 z.record[k+1]={Kind::CHILD,0,right_weight,height,index,1,p.depth+1,2*p.address+1,none};
 z.count+=2;
 if(!valid(z))return Result::HOLD;
 m=z;return Result::PASS;
}
struct Curve {
 U source{};unsigned index{},tree_id{},depth{},address{};
 U height{};I weight{};Scalar height_coordinate{},value{},reference{};
};
// q=H*d, signed height coordinate n/d in [-H,H].
// All intermediate magnitudes <=1e15 for admitted inputs.
constexpr Result evaluate(const Map& m,unsigned index,I n,U d,Curve& out) noexcept {
 if(!valid(m)||index<2||index>=m.count||!d||d>1000)return Result::REJECTED;
 const auto& c=m.record[index];const I q=static_cast<I>(c.height*d);
 if(n<-q||n>q)return Result::REJECTED;
 const U denominator=static_cast<U>(q*q);
 Curve z{m.record[0].source,index,index-1,c.depth,c.address,c.height,c.weight,{n,d},
 {c.weight*(q*q-n*n),denominator},{c.weight*(q-n)*(q+n),denominator}};
 if(z.value.n!=z.reference.n||z.value.d!=z.reference.d)return Result::HOLD;
 out=z;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
