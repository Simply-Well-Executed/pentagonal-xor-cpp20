// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_MONEYCYCLE.hpp"
#include "SILVERTHREAD_TEE_TAIL.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::CICLACLONE {
namespace M=MONEYCYCLE;namespace G=M::G;
namespace S=::JEWLIESTLONSTAR::SILVERTHREAD_TEE_TAIL;
inline constexpr bool RELEASE_HOLD=true,NATIVE_MUTATION_ENABLED=false;
inline constexpr unsigned COREAO_HEAD=9,COREAO_MEDIAN=6,COREAO_TAIL=9;
enum class STATUS { HOLD,REJECTED,MODEL_MATCH };
struct TOPOLOGY { U cells;unsigned shards; };
constexpr bool valid(TOPOLOGY t) noexcept {return t.shards<=9&&t.shards<=t.cells;}
struct COORD { unsigned shard;U offset; };
constexpr bool stripe(TOPOLOGY t,U cell,COORD& out) noexcept {
 if(!valid(t)||cell>=t.cells)return false;
 const unsigned n=t.shards?t.shards:1;
 out={static_cast<unsigned>(cell%n),cell/n};return true;
}
constexpr bool unstripe(TOPOLOGY t,COORD c,U& cell) noexcept {
 if(!valid(t))return false;
 const unsigned n=t.shards?t.shards:1;
 if(c.shard>=n||c.offset>(~U{0}-c.shard)/n)return false;
 U x=c.offset*n+c.shard;if(x>=t.cells)return false;cell=x;return true;
}
// Proposed TAROMINT adapter: repository canonical implementation not located.
// Stable logical cell, reversible striping, no native placement or mutation.
struct ID { U node,domain,custody; };
constexpr bool valid_id(ID x) noexcept {return x.node&&x.domain&&x.custody;}
constexpr bool independent(ID a,ID b) noexcept {
 return valid_id(a)&&valid_id(b)&&a.node!=b.node&&a.domain!=b.domain&&a.custody!=b.custody;
}
// Exact canonical payload is copied; runtime identities, credentials, and
// authority are intentionally not copied. Separate immutable sources required.
template<class Source,class Replica>
constexpr STATUS reconcile(const G::OBJECT& canonical,unsigned size,ID a,ID b,
 Source& source,Replica& replica,bool fresh) noexcept {
 if(!valid_id(a)||!valid_id(b))return STATUS::REJECTED;
 const auto key=canonical.value.key;
 bool missing=!independent(a,b)||!fresh,conflict=false;
 auto sink=[&](unsigned at,const unsigned char* p,unsigned n) constexpr noexcept {
  unsigned char x[G::WORKSPACE]{},y[G::WORKSPACE]{};
  auto u=source(at,x,n),v=replica(at,y,n);
  if(u>1||v>1){conflict=true;return false;}
  for(unsigned j=0;j<n;++j)if((u==1&&x[j]!=p[j])||(v==1&&y[j]!=p[j])){
   conflict=true;return false;
  }
  if(!u||!v){missing=true;return true;}
  // Exact chunk comparison via SILVERTHREAD, absolute object offsets.
  for(unsigned j=0;j<n;j+=64){
   unsigned count=n-j<64?n-j:64;
   S::RECORD l{key.manifest,key.epoch,a.custody,key.first+1,at+j,at+j,count,
    at+j?S::EDGE::CONTINUE:S::EDGE::START,{}};
   auto r=l;r.custody=b.custody;
   for(unsigned k=0;k<count;++k){l.bytes[k]=x[j+k];r.bytes[k]=y[j+k];}
   if(!S::same(l,r)){conflict=true;return false;}
  }
  return true;
 };
 unsigned total=0;
 if(!G::encode_stream(canonical,sink,total)||conflict||total!=size)return STATUS::REJECTED;
 return missing?STATUS::HOLD:STATUS::MODEL_MATCH;
}
// Fencing is a local model. An external consensus/lease authority and
// storage-side fencing enforcement are necessary for distributed safety.
struct LEASE { U manifest,epoch,term,writer,first,count; };
constexpr bool valid_lease(LEASE x) noexcept {
 return x.manifest&&x.epoch&&x.term&&x.writer&&x.count&&
 x.first<4096&&x.count<=4096-x.first;
}
constexpr bool overlap(LEASE a,LEASE b) noexcept {
 return a.first<b.first+b.count&&b.first<a.first+a.count;
}
struct FEDERATION { U manifest,epoch,term,writer;bool fenced; };
constexpr STATUS federation(const FEDERATION& f,LEASE a,LEASE b,
 STATUS evidence,bool authorized,bool independent_witness) noexcept {
 if(!valid_lease(a)||!valid_lease(b)||a.manifest!=f.manifest||b.manifest!=f.manifest||
 a.epoch!=f.epoch||b.epoch!=f.epoch||a.term!=f.term||b.term!=f.term||
 (overlap(a,b)&&a.writer!=b.writer)||evidence==STATUS::REJECTED)return STATUS::REJECTED;
 if(a.writer!=f.writer||b.writer!=f.writer)return STATUS::REJECTED;
 if(!f.fenced||!authorized||!independent_witness||evidence!=STATUS::MODEL_MATCH)return STATUS::HOLD;
 return STATUS::MODEL_MATCH;
}
constexpr bool fixtures() noexcept {
 for(U cells=0;cells<=9;++cells)for(unsigned shards=0;shards<=9;++shards){
  TOPOLOGY t{cells,shards};if(valid(t)!=(shards<=cells))return false;
  if(!valid(t))continue;
  unsigned occupancy[9]{};
  for(U i=0;i<cells;++i){COORD c{};U back=0;
   if(!stripe(t,i,c)||!unstripe(t,c,back)||back!=i)return false;++occupancy[c.shard];
  }
  for(unsigned i=0;i<shards;++i)if(!occupancy[i])return false;
 }
 FEDERATION f{9,8,1,7,true};
 LEASE a{9,8,1,7,0,32},b=a;
 if(federation(f,a,b,STATUS::MODEL_MATCH,true,true)!=STATUS::MODEL_MATCH)return false;
 b.writer=8;if(federation(f,a,b,STATUS::MODEL_MATCH,true,true)!=STATUS::REJECTED)return false;
 b=a;b.term=2;if(federation(f,a,b,STATUS::MODEL_MATCH,true,true)!=STATUS::REJECTED)return false;
 b=a;f.fenced=false;
 return federation(f,a,b,STATUS::MODEL_MATCH,true,true)==STATUS::HOLD;
}
}
