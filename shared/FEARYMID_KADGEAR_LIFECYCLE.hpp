// SPDX-License-Identifier: 0BSD
#pragma once
#include "FEARYMID_KADGEAR_HISTORY.hpp"
namespace JEWLIESTLONSTAR::LOGGIJEWLA::FEARYMID::KADGEAR::LIFECYCLE {
enum class EXTENT { INVALID, STASIS, GROWTH, SHRINKAGE, OBLITERATION, SUBSTITUTION, MIXED };
constexpr EXTENT classify(const GENOME& a,const GENOME& b) noexcept {
 if(!valid(a)||!valid(b)||!same_axis(a.axis,b.axis)||a.first!=b.first)
  return EXTENT::INVALID;
 const unsigned n=a.count<b.count?a.count:b.count;
 bool same=true;
 for(unsigned i=0;i<n;++i)
  if(a.chromosome[i/SEGMENT].packed[i%SEGMENT]!=
     b.chromosome[i/SEGMENT].packed[i%SEGMENT])same=false;
 if(!same)return a.count==b.count?EXTENT::SUBSTITUTION:EXTENT::MIXED;
 if(a.count==b.count)return EXTENT::STASIS;
 if(a.count<b.count)return EXTENT::GROWTH;
 return b.count?EXTENT::SHRINKAGE:EXTENT::OBLITERATION;
}
// Logical binding only. Native handle identity, path resolution, reparse
// point inspection and exclusive custody must be supplied independently.
struct TARGET { U volume,object,incarnation; };
constexpr bool valid_target(TARGET t) noexcept {
 return t.volume&&t.object&&t.incarnation;
}
constexpr bool same_target(TARGET a,TARGET b) noexcept {
 return a.volume==b.volume&&a.object==b.object&&a.incarnation==b.incarnation;
}
enum class LINK_KIND { DIRECT, SYMBOLIC };
struct BINDING { U alias,revision; TARGET target; LINK_KIND kind; };
enum class LINK { INVALID, STASIS, EXCHANGE, KIND_CHANGE };
constexpr LINK classify_link(BINDING a,BINDING b) noexcept {
 if(!a.alias||a.alias!=b.alias||!a.revision||!b.revision||
    !valid_target(a.target)||!valid_target(b.target)||
    static_cast<unsigned>(a.kind)>1||static_cast<unsigned>(b.kind)>1)
  return LINK::INVALID;
 const bool same=same_target(a.target,b.target)&&a.kind==b.kind;
 if(same)return a.revision==b.revision?LINK::STASIS:LINK::INVALID;
 if(a.revision==~U{0}||b.revision!=a.revision+1)return LINK::INVALID;
 return a.kind!=b.kind?LINK::KIND_CHANGE:LINK::EXCHANGE;
}
enum class OBSERVATION { UNKNOWN, RESOLVED, MISSING, LOOP, ESCAPE, CHANGED };
enum class RESULT { HOLD, REJECTED, MATCH };
constexpr RESULT verify_binding(BINDING expected,BINDING observed,
 OBSERVATION state,bool stable_handle,bool authorized_root) noexcept {
 if(!expected.alias||!expected.revision||!valid_target(expected.target)||
 static_cast<unsigned>(expected.kind)>1)return RESULT::REJECTED;
 if(state==OBSERVATION::UNKNOWN||state==OBSERVATION::MISSING)return RESULT::HOLD;
 if(state!=OBSERVATION::RESOLVED||!authorized_root||
    classify_link(expected,observed)!=LINK::STASIS)return RESULT::REJECTED;
 return stable_handle?RESULT::MATCH:RESULT::HOLD;
}
// Classification is not authorization. Never mutate, delete, or retarget.
inline constexpr bool NATIVE_MUTATION_ENABLED=false;
constexpr bool fixtures() noexcept {
 GENOME full{{1,2,3,4},10,VERSION,0,{}};CELL c{};
 for(unsigned i=0;i<256;++i)
  if(!FEARYMID::decode(i%TOTAL,c)||!append(full,full.axis,10+i,c))return false;
 GENOME prefix{full.axis,full.first,VERSION,0,{}};
 for(unsigned n=0;n<=256;++n){
  if(classify(prefix,prefix)!=EXTENT::STASIS)return false;
  if(classify(full,prefix)!=(n==0?EXTENT::OBLITERATION:
   n==256?EXTENT::STASIS:EXTENT::SHRINKAGE))return false;
  if(classify(prefix,full)!=(n==256?EXTENT::STASIS:EXTENT::GROWTH))return false;
  if(n<256){
   auto changed=full;auto& p=changed.chromosome[n/SEGMENT].packed[n%SEGMENT];
   p=static_cast<unsigned char>((p+1)%TOTAL);
   if(classify(full,changed)!=EXTENT::SUBSTITUTION)return false;
   if(!FEARYMID::decode(n%TOTAL,c)||!append(prefix,prefix.axis,10+n,c))return false;
   if(n<255&&classify(changed,prefix)!=EXTENT::MIXED)return false;
  }
 }
 auto invalid=full;invalid.axis.source=99;
 if(classify(full,invalid)!=EXTENT::INVALID)return false;
 BINDING a{1,1,{2,3,4},LINK_KIND::SYMBOLIC},b=a;
 if(classify_link(a,b)!=LINK::STASIS)return false;
 b.target.object=5;
 if(classify_link(a,b)!=LINK::INVALID)return false;
 ++b.revision;if(classify_link(a,b)!=LINK::EXCHANGE)return false;
 b.kind=LINK_KIND::DIRECT;if(classify_link(a,b)!=LINK::KIND_CHANGE)return false;
 if(verify_binding(a,b,OBSERVATION::RESOLVED,true,true)!=RESULT::REJECTED)return false;
 if(verify_binding(a,a,OBSERVATION::LOOP,true,true)!=RESULT::REJECTED)return false;
 if(verify_binding(a,a,OBSERVATION::ESCAPE,true,true)!=RESULT::REJECTED)return false;
 if(verify_binding(a,a,OBSERVATION::CHANGED,true,true)!=RESULT::REJECTED)return false;
 if(verify_binding(a,a,OBSERVATION::MISSING,true,true)!=RESULT::HOLD)return false;
 if(verify_binding(a,a,OBSERVATION::RESOLVED,false,true)!=RESULT::HOLD)return false;
 return verify_binding(a,a,OBSERVATION::RESOLVED,true,true)==RESULT::MATCH;
}
}
