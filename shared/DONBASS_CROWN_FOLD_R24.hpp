/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_JUNGIAN_CROWN_R23.hpp"
#include "INFINITI_RATIONAL.hpp"
// Ordered plane descriptors and lossless common-axis join.
// No inferred reflection angle, physical fold, or change to historical phases.
namespace SWE::DONBASS::BUF33::CROWN_FOLD_R24 {
namespace C=::SWE::DONBASS::BUF33::CROWN_R23;
namespace V=C::V;
namespace R=::SWE::economics::INFINITI_RATIONAL;
using AXIS=V::AXIS;
struct PLANE { AXIS first,second; };
constexpr bool same(PLANE a,PLANE b) noexcept {
 return a.first==b.first&&a.second==b.second;
}
inline constexpr PLANE CALCI{AXIS::X,AXIS::Y};
inline constexpr PLANE CALCU{AXIS::Z,AXIS::Y};
inline constexpr PLANE CROCODILE_ALIGATOR{AXIS::X,AXIS::Z};
struct FOLD_VIEW { V::VIEW view{};V::ZED frame{};PLANE xy{},zy{},xz{}; };
struct REPORT { C::REPORT original{};FOLD_VIEW folds[5]{}; };
constexpr bool inspect(const C::CROWN& crown,REPORT& out) noexcept {
 REPORT r{};
 if(!C::inspect(crown,r.original))return false;
 for(unsigned i=0;i<5;++i)
  r.folds[i]={V::VIEWS[i],crown.vistas.context,CALCI,CALCU,CROCODILE_ALIGATOR};
 out=r;return true;
}
constexpr bool known_view(V::VIEW view) noexcept {
 for(auto v:V::VIEWS)if(v==view)return true;
 return false;
}
struct KEY { V::ZED frame{};V::VIEW view{};V::U point{}; };
constexpr bool valid(KEY k) noexcept {
 return V::valid(k.frame)&&known_view(k.view)&&k.point!=0;
}
constexpr bool same(KEY a,KEY b) noexcept {
 return V::same(a.frame,b.frame)&&a.view==b.view&&a.point==b.point;
}
template<unsigned N> using Q=R::RATIONAL<N>;
template<unsigned N> constexpr bool raw_equal(const Q<N>& a,const Q<N>& b) noexcept {
 return a.kind==b.kind&&a.negative==b.negative&&
 R::cmp(a.numerator,b.numerator)==0&&R::cmp(a.denominator,b.denominator)==0;
}
// Normalize copies; no cross-product overflow and no source normalization.
template<unsigned N> constexpr bool value_equal(Q<N> a,Q<N> b) noexcept {
 return R::accounting(a)&&R::accounting(b)&&
 R::normalize(a)==R::STATE::EXACT&&R::normalize(b)==R::STATE::EXACT&&raw_equal(a,b);
}
template<unsigned N> struct XY { KEY key{};Q<N> x{},y{}; };
template<unsigned N> struct ZY { KEY key{};Q<N> z{},y{}; };
template<unsigned N> struct XZ { KEY key{};Q<N> x{},z{}; };
template<unsigned N> struct JOIN {
 XY<N> calci{};ZY<N> calcu{};XZ<N> xz{};Q<N> shared_y{};
};
enum class STATUS:unsigned { EXACT,INVALID,MISMATCH };
template<unsigned N> constexpr STATUS join(const XY<N>& a,const ZY<N>& b,JOIN<N>& out) noexcept {
 if(!valid(a.key)||!valid(b.key)||!R::accounting(a.x)||!R::accounting(a.y)||
    !R::accounting(b.z)||!R::accounting(b.y))return STATUS::INVALID;
 if(!same(a.key,b.key)||!value_equal(a.y,b.y))return STATUS::MISMATCH;
 out={a,b,{a.key,a.x,b.z},a.y};return STATUS::EXACT;
}
template<unsigned N> constexpr bool consistent(const JOIN<N>& j) noexcept {
 JOIN<N> expected{};
 return join(j.calci,j.calcu,expected)==STATUS::EXACT&&same(j.xz.key,expected.xz.key)&&
 raw_equal(j.xz.x,expected.xz.x)&&raw_equal(j.xz.z,expected.xz.z)&&
 raw_equal(j.shared_y,expected.shared_y);
}
template<unsigned N> constexpr bool recover(const JOIN<N>& j,XY<N>& a,ZY<N>& b) noexcept {
 if(!consistent(j))return false;
 a=j.calci;b=j.calcu;return true;
}
// Grid-level keyed join with unique match per record, not a Cartesian product.
// Retain original right-grid indices; left order is canonical for this record.
template<unsigned N,unsigned K> requires(K>0&&K<=64)
struct GRID {
 JOIN<N> point[K]{};
 unsigned right_index[K]{};
};
template<unsigned N,unsigned K> requires(K>0&&K<=64)
constexpr STATUS join_grid(const XY<N> (&xy)[K],const ZY<N> (&zy)[K],GRID<N,K>& out) noexcept {
 GRID<N,K> g{};bool used[K]{};
 for(unsigned i=0;i<K;++i){
  unsigned match=K;
  for(unsigned j=0;j<K;++j)if(same(xy[i].key,zy[j].key)){
   if(match!=K)return STATUS::MISMATCH;
   match=j;
  }
  if(match==K||used[match])return STATUS::MISMATCH;
  auto status=join(xy[i],zy[match],g.point[i]);
  if(status!=STATUS::EXACT)return status;
  used[match]=true;g.right_index[i]=match;
 }
 out=g;return STATUS::EXACT;
}
template<unsigned N,unsigned K> requires(K>0&&K<=64)
constexpr bool recover_grid(const GRID<N,K>& g,XY<N> (&xy)[K],ZY<N> (&zy)[K]) noexcept {
 bool used[K]{};
 for(unsigned i=0;i<K;++i){
  const unsigned j=g.right_index[i];
  if(j>=K||used[j]||!consistent(g.point[i]))return false;
  for(unsigned k=0;k<i;++k)if(same(g.point[k].calci.key,g.point[i].calci.key))return false;
  used[j]=true;
 }
 for(unsigned i=0;i<K;++i){xy[i]=g.point[i].calci;zy[g.right_index[i]]=g.point[i].calcu;}
 return true;
}
inline constexpr bool GEOMETRIC_FOLD_OPERATOR_DEFINED=false;
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
static_assert(CALCI.first==AXIS::X&&CALCI.second==AXIS::Y&&
 CALCU.first==AXIS::Z&&CALCU.second==AXIS::Y&&
 CROCODILE_ALIGATOR.first==AXIS::X&&CROCODILE_ALIGATOR.second==AXIS::Z);
}
