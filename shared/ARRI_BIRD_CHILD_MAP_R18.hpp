/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
// Abstract mathematical curve family and structural MAP only.
// No game answer key, obstacle model, navigation or control.
namespace SWE::ARRI_BIRD_CHILD_MAP_R18 {
using I=long long;using U=unsigned long long;
inline constexpr unsigned capacity=63,none=capacity,max_depth=5;
enum class Result:unsigned {PASS,REJECTED,HOLD};
struct Scalar {I n{};U d{};};
struct Child {I height{};unsigned parent=none,slot{},depth{},address{},first=none;};
struct Map {U source{};unsigned count{};Child child[capacity]{};};
constexpr bool height_valid(I h) noexcept {return h&&h>=-1000&&h<=1000;}
constexpr bool valid(const Map& m) noexcept {
 if(!m.source||m.count<3||m.count>capacity||!(m.count&1u))return false;
 const auto& root=m.child[0];
 if(root.height||root.parent!=none||root.slot||root.depth||root.address||root.first!=1)return false;
 for(unsigned i=0;i<m.count;++i){
  const auto& c=m.child[i];
  if(i){
   if(!height_valid(c.height)||c.parent>=i||c.slot>1)return false;
   const auto& p=m.child[c.parent];
   if(p.first==none||p.first+c.slot!=i||p.depth>=max_depth||
    c.depth!=p.depth+1||c.address!=2*p.address+c.slot)return false;
  }
  if(c.first!=none){
   if(c.depth>=max_depth||c.first<=i||c.first>=m.count-1)return false;
   for(unsigned k=0;k<2;++k){
    const auto& w=m.child[c.first+k];
    if(w.parent!=i||w.slot!=k)return false;
   }
  }
 }
 for(unsigned i=m.count;i<capacity;++i){
  const auto& c=m.child[i];
  if(c.height||c.parent!=none||c.slot||c.depth||c.address||c.first!=none)return false;
 }
 return true;
}
// Each parent has exactly two child entries or none. Append only;
// existing IDs and binary structural addresses are retained.
constexpr bool initialize(U source,I left,I right,Map& out) noexcept {
 if(!source||!height_valid(left)||!height_valid(right))return false;
 Map z{};z.source=source;z.count=3;z.child[0].first=1;
 z.child[1]={left,0,0,1,0,none};z.child[2]={right,0,1,1,1,none};
 if(!valid(z))return false;
 out=z;return true;
}
constexpr Result children(Map& m,unsigned id,I left,I right) noexcept {
 if(!valid(m)||id>=m.count||!height_valid(left)||!height_valid(right))return Result::REJECTED;
 const auto& p=m.child[id];
 if(p.first!=none||p.depth>=max_depth||m.count>capacity-2)return Result::HOLD;
 Map z=m;const unsigned k=z.count;
 z.child[id].first=k;
 z.child[k]={left,id,0,p.depth+1,2*p.address,none};
 z.child[k+1]={right,id,1,p.depth+1,2*p.address+1,none};
 z.count+=2;
 if(!valid(z))return Result::HOLD;
 m=z;return Result::PASS;
}
struct Curve {U source{};unsigned id{},depth{},address{};Scalar x{},y{},reference{};};
// Illustrative normalized family y=h*(1-x*x). Distinct child IDs
// do not imply different coefficients. No physical interpretation.
constexpr Result evaluate(const Map& m,unsigned id,I n,U d,Curve& out) noexcept {
 if(!valid(m)||!id||id>=m.count||!d||d>1000||
 n< -static_cast<I>(d)||n>static_cast<I>(d))return Result::REJECTED;
 const auto& c=m.child[id];const I den=static_cast<I>(d);
 Curve z{m.source,id,c.depth,c.address,{n,d},
 {c.height*(den*den-n*n),d*d},{c.height*(den-n)*(den+n),d*d}};
 if(z.y.n!=z.reference.n||z.y.d!=z.reference.d)return Result::HOLD;
 out=z;return Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
