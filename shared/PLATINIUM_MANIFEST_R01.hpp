// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLATINIUM_TREE_HASH.hpp"
namespace GLONASS::PLATINIUM::MANIFEST_R01 {
using TREE::U64;using TREE_HASH::Byte;
inline constexpr bool RELEASE_HOLD=true;
struct PIN {const char* file;const char* blob;const char* root;U64 count,leaves;};
inline constexpr PIN pins[]{
 {"Z.jsonl","af6a216b987256bf40fd5fcffc5f9ef1e48844b8","e16d40701d09f1f0f52c3f42af4b9d2421d474c1",2241,2150},
 {"H.jsonl","39e2509c298b0532bf5bc91c2bfc4025ad0cfdee","8956498bf244c316d82bec498e8224a922c2c000",2293,2202},
 {"B.jsonl","1ce289cbba4383788df1f34e7e3de238f614d4cc","0947ddac9bc65ad5e520a0b74a66fa441c625ec8",2243,2152},
 {"U.jsonl","76ecc0150a57e8a00b1db82b9b55f9370664e9bd","9de253c3ae0ff0f313537174834fd52abc3e4c79",2295,2204}};
inline constexpr const char* index_oid="c272e4dab388e5b8e7aa41b5dce242a1a9f8faa4";
inline constexpr const char* custody_oid="251837ac937cf4bfd1b8e37b946448baed36a4e4";
inline constexpr const char* report_oid="e01f1d9d0c638524c7fdf44df8d1d1043423000e";
// Deliberately restricted to exact R01 ASCII JSONL. No general JSON,
// escaping, normalization, CRLF conversion or silent schema evolution.
struct CURSOR {
 const Byte* p;U64 n,pos{};
 constexpr bool literal(const char*s)noexcept{
  while(*s){if(pos==n||p[pos]!=static_cast<Byte>(*s++))return false;++pos;}return true;
 }
 constexpr bool number(U64&v)noexcept{
  v=0;if(pos==n||p[pos]<48||p[pos]>57)return false;
  if(p[pos]==48){++pos;return pos==n||p[pos]<48||p[pos]>57;}
  while(pos<n&&p[pos]>=48&&p[pos]<=57){U64 d=p[pos++]-48;if(v>(~U64(0)-d)/10)return false;v=v*10+d;}return true;
 }
 template<unsigned N> constexpr bool string(char(&out)[N])noexcept{
  if(!literal("\""))return false;unsigned i=0;
  while(pos<n&&p[pos]!=34){Byte b=p[pos++];if(b<32||b>126||b==92||i+1>=N)return false;out[i++]=static_cast<char>(b);}
  out[i]=0;return literal("\"");
 }
 constexpr bool header()noexcept{while(pos<n&&p[pos]!=10)++pos;return literal("\n");}
};
struct ROW {char path[128]{},oid[41]{};U64 size{};};
template<unsigned N> struct LANE {
 ROW rows[N]{};TREE::ENTRY entries[N]{};U64 count{},leaves{};const char* root{};
 LANE()=default;LANE(const LANE&)=delete;LANE& operator=(const LANE&)=delete;
 TREE::SNAPSHOT view()const noexcept{return {root,entries,count};}
};
template<unsigned N> bool ingest(LANE<N>&out,const Byte*p,U64 n,unsigned lane)noexcept{
 out.count=0;out.leaves=0;out.root=nullptr;
 if(lane>=4||pins[lane].count>N||!FRESH_GitBlob::verify(p,n,pins[lane].blob,40))return false;
 CURSOR c{p,n};if(!c.header())return false;
 U64 leaves=0;
 for(U64 i=0;i<pins[lane].count;++i){
  auto&r=out.rows[i];r.size=0;U64 ordinal=0;char mode[7]{},type[7]{};
  if(!c.literal("{\"ordinal\":")||!c.number(ordinal)||ordinal!=i||
   !c.literal(",\"path\":")||!c.string(r.path)||!c.literal(",\"mode\":")||!c.string(mode)||
   !c.literal(",\"type\":")||!c.string(type)||!c.literal(",\"oid\":")||!c.string(r.oid))return false;
  TREE::MODE m;TREE::TYPE t;
  if(TREE::eq(mode,"100644")&&TREE::eq(type,"blob")){
   m=TREE::MODE::FILE;t=TREE::TYPE::BLOB;++leaves;
   if(!c.literal(",\"size\":")||!c.number(r.size))return false;
  }else if(TREE::eq(mode,"040000")&&TREE::eq(type,"tree")){m=TREE::MODE::DIRECTORY;t=TREE::TYPE::TREE;}
  else return false;
  out.entries[i]={r.path,m,t,r.oid};
  if(!TREE::entry_valid(out.entries[i])||!c.literal("}\n"))return false;
 }
 if(c.pos!=n||leaves!=pins[lane].leaves)return false;
 TREE::SNAPSHOT s{pins[lane].root,out.entries,pins[lane].count};
 if(!TREE::valid(s))return false;
 out.root=s.root;out.count=s.count;out.leaves=leaves;return true;
}
struct LEAF {char oid[41]{};U64 size{},counts[4]{};};
template<unsigned N> bool index(LEAF(&out)[N],const Byte*p,U64 n)noexcept{
 if(N!=2199||!FRESH_GitBlob::verify(p,n,index_oid,40))return false;
 CURSOR c{p,n};if(!c.header())return false;
 for(unsigned i=0;i<N;++i){auto&r=out[i];
  if(!c.literal("{\"oid\":")||!c.string(r.oid)||!TREE::oid(r.oid)||
   !c.literal(",\"type\":\"blob\",\"size\":")||!c.number(r.size)||
   !c.literal(",\"counts\":{\"Z\":")||!c.number(r.counts[0])||
   !c.literal(",\"H\":")||!c.number(r.counts[1])||
   !c.literal(",\"B\":")||!c.number(r.counts[2])||
   !c.literal(",\"U\":")||!c.number(r.counts[3])||!c.literal("}}\n"))return false;
  if(i){unsigned k=0;while(k<40&&out[i-1].oid[k]==r.oid[k])++k;
   if(k==40||out[i-1].oid[k]>=r.oid[k])return false;}
 }return c.pos==n;
}
template<unsigned N,unsigned M> bool reconcile_index(const LANE<N>(&lanes)[4],const LEAF(&idx)[M])noexcept{
 U64 seen[M][4]{};U64 total=0;
 for(unsigned l=0;l<4;++l)for(U64 i=0;i<lanes[l].count;++i){
  if(lanes[l].entries[i].type!=TREE::TYPE::BLOB)continue;
  const auto&r=lanes[l].rows[i];unsigned j=0;while(j<M&&!TREE::eq(idx[j].oid,r.oid))++j;
  if(j==M||idx[j].size!=r.size)return false;++seen[j][l];++total;
 }
 if(total!=8708)return false;
 for(unsigned j=0;j<M;++j)for(unsigned l=0;l<4;++l)if(seen[j][l]!=idx[j].counts[l])return false;
 return true;
}
// Independent reverse patch checks across all unique leaf paths, including
// unchanged leaves. Both inverse deltas must restore the exact Z before-image.
struct DELTA {U64 h{},b{},u{},added_h{},modified_h{},added_b{},deleted{},conflicts{},paths{};};
template<unsigned N> bool reconcile(const LANE<N>(&lanes)[4],DELTA&out)noexcept{
 TREE::SNAPSHOT s[]{lanes[0].view(),lanes[1].view(),lanes[2].view(),lanes[3].view()};
 DELTA d{};
 for(unsigned l=0;l<4;++l)if(lanes[l].count!=pins[l].count)return false;
 for(unsigned l=0;l<4;++l)for(U64 i=0;i<s[l].count;++i){
  const char*p=s[l].entries[i].path;bool prior=false;
  for(unsigned k=0;k<l;++k)if(TREE::find(s[k],p))prior=true;
  if(prior)continue;
  const TREE::ENTRY* e[4]{};for(unsigned k=0;k<4;++k)e[k]=TREE::find(s[k],p);
  bool dir=false;for(auto x:e)if(x&&x->type==TREE::TYPE::TREE)dir=true;
  if(dir){for(auto x:e)if(!x||x->type!=TREE::TYPE::TREE)return false;continue;}
  ++d.paths;
  bool h=!TREE::same(e[0],e[1]),b=!TREE::same(e[0],e[2]),u=!TREE::same(e[0],e[3]);
  if(h){++d.h;if(!e[0])++d.added_h;else if(!e[1])++d.deleted;else ++d.modified_h;}
  if(b){++d.b;if(!e[0])++d.added_b;else if(!e[2])++d.deleted;}
  if(u)++d.u;if(h&&b){++d.conflicts;return false;}
  if(!TREE::same(h?e[1]:b?e[2]:e[0],e[3]))return false;
  // Compare U->H patch to B->Z and U->B to H->Z.
  bool uh=!TREE::same(e[3],e[1]),ub=!TREE::same(e[3],e[2]);
  if(uh!=b||ub!=h)return false;
  if(uh&&(!TREE::same(e[3],e[2])||!TREE::same(e[1],e[0])))return false;
  if(ub&&(!TREE::same(e[3],e[1])||!TREE::same(e[2],e[0])))return false;
  const auto* restored=e[3];if(uh)restored=e[1];if(ub)restored=e[2];
  if(!TREE::same(restored,e[0]))return false;
 }
 out=d;return d.paths==2204&&d.h==101&&d.b==2&&d.u==103&&d.added_h==52&&d.modified_h==49&&d.added_b==2&&!d.deleted&&!d.conflicts;
}
}
