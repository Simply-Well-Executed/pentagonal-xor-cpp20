// SPDX-License-Identifier: 0BSD
#pragma once
namespace PRINTEXAS::ERROR_MARK {
// Explicit full unsigned-byte domain, ordinary integer row-vector
// multiplication by a binary 4x4 operator. Not a general matrix library.
inline constexpr unsigned LIMIT=255,STATES=256;
enum MARK:unsigned {OK=0,EM01_CAPACITY=1,EM02_INFORMATION=2,
 EM03_NO_INVERSE=4,EM04_RECONCILIATION=8,EM05_WITNESS=16,INVALID_DOMAIN=32};
struct MATRIX {unsigned a[4][4]{};};
struct VECTOR {unsigned a[4]{};};
struct REPORT {unsigned marks{};int determinant{};unsigned maximum[4]{};};
constexpr int det3(int a,int b,int c,int d,int e,int f,int g,int h,int i) noexcept {
 return a*(e*i-f*h)-b*(d*i-f*g)+c*(d*h-e*g);
}
constexpr REPORT inspect(const MATRIX& m) noexcept {
 REPORT r{};
 for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j){
  if(m.a[i][j]>1){r.marks=INVALID_DOMAIN;return r;}
  r.maximum[j]+=LIMIT*m.a[i][j];
 }
 for(unsigned j=0;j<4;++j){
  if(r.maximum[j]>LIMIT)r.marks|=EM01_CAPACITY;
  int v[9]{};unsigned k=0;
  for(unsigned i=1;i<4;++i)for(unsigned c=0;c<4;++c)
   if(c!=j)v[k++]=static_cast<int>(m.a[i][c]);
  const int minor=det3(v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7],v[8]);
  r.determinant+=(j%2?-1:1)*static_cast<int>(m.a[0][j])*minor;
 }
 if(!r.determinant)r.marks|=EM02_INFORMATION|EM03_NO_INVERSE;
 // Full-box capacity implies at most one 1 per column. Nonzero
 // determinant then implies exactly one per column AND per row.
 // Hence qualified operators are precisely permutations, inverse=transpose.
 return r;
}
constexpr bool equal(const VECTOR& a,const VECTOR& b) noexcept {
 for(unsigned i=0;i<4;++i)if(a.a[i]!=b.a[i])return false;
 return true;
}
constexpr unsigned transform(const MATRIX& m,const VECTOR& in,VECTOR& out,bool reverse) noexcept {
 const auto r=inspect(m);if(r.marks)return r.marks;
 for(auto v:in.a)if(v>LIMIT)return EM01_CAPACITY;
 VECTOR candidate{};
 for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j)
  candidate.a[j]+=in.a[i]*(reverse?m.a[j][i]:m.a[i][j]);
 out=candidate;return OK;
}
constexpr unsigned tx(const MATRIX& m,const VECTOR& in,VECTOR& out) noexcept {
 return transform(m,in,out,false);
}
constexpr unsigned rx(const MATRIX& m,const VECTOR& in,VECTOR& out) noexcept {
 return transform(m,in,out,true);
}
constexpr unsigned reconcile(const VECTOR& original,const VECTOR& reconstructed) noexcept {
 return equal(original,reconstructed)?OK:EM04_RECONCILIATION;
}
// EM05 reserved: independent witness authority is not supplied by this model.
inline constexpr bool RELEASE_HOLD=true;
}
