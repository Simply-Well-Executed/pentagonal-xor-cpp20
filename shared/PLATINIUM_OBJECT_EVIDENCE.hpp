// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLATINIUM_ATOMIC_CUSTODY.hpp"

namespace GLONASS::PLATINIUM::OBJECT_EVIDENCE {
using TREE::U64;
using TREE_HASH::Byte;
using TREE_HASH::Digest;
using TREE_HASH::SHA1;
enum class KIND:unsigned char { BLOB,COMMIT };
struct OBJECT { KIND kind; const char* oid; const Byte* bytes; U64 size; };
constexpr bool hash(const OBJECT&o) noexcept {
 if(!TREE::oid(o.oid)||(!o.bytes&&o.size))return false;
 SHA1 s;Digest d{};
 const char* prefix=o.kind==KIND::BLOB?"blob ":o.kind==KIND::COMMIT?"commit ":nullptr;
 return prefix&&TREE_HASH::text(s,prefix)&&TREE_HASH::decimal(s,o.size)&&
 TREE_HASH::byte(s,0)&&s.update(o.bytes,o.size)&&s.finish(d)&&FRESH_GitBlob::matches(d,o.oid,40);
}
constexpr bool line_oid(const OBJECT&o,U64 at,const char* prefix,unsigned n,char(&out)[41]) noexcept {
 if(at>o.size||o.size-at<U64(n)+41)return false;
 for(unsigned i=0;i<n;++i)if(o.bytes[at+i]!=static_cast<Byte>(prefix[i]))return false;
 for(unsigned i=0;i<40;++i)out[i]=static_cast<char>(o.bytes[at+n+i]);
 out[40]=0;return TREE::oid(out)&&o.bytes[at+n+40]==10;
}
template<unsigned MAX_PARENTS> struct COMMIT {
 char tree[41]{};char parents[MAX_PARENTS][41]{};unsigned count{};bool valid{};
};
template<unsigned P> constexpr COMMIT<P> parse(const OBJECT&o) noexcept {
 static_assert(P>0);
 COMMIT<P> r{};
 if(o.kind!=KIND::COMMIT||!hash(o)||!line_oid(o,0,"tree ",5,r.tree))return r;
 U64 at=46;
 while(at<o.size&&o.bytes[at]=='p'){
 // Only consecutive canonical parent headers are accepted.
 if(r.count==P||!line_oid(o,at,"parent ",7,r.parents[r.count]))return {};
 ++r.count;at+=48;
 }
 // Require author and committer headers, then a blank header terminator.
 // Reject misplaced tree/parent headers, but preserve other headers verbatim.
 bool author=false,committer=false;
 while(at<o.size){
 U64 end=at;while(end<o.size&&o.bytes[end]!=10){if(!o.bytes[end])return {};++end;}
 if(end==o.size)return {};
 if(end==at){r.valid=author&&committer;return r;}
 auto starts=[&](const char*p,unsigned n) constexpr noexcept {
 if(end-at<n)return false;for(unsigned i=0;i<n;++i)if(o.bytes[at+i]!=static_cast<Byte>(p[i]))return false;return true;};
 if(starts("tree ",5)||starts("parent ",7))return {};
 if(starts("author ",7)){if(author||committer)return {};author=true;}
 if(starts("committer ",10)){if(!author||committer)return {};committer=true;}
 at=end+1;
 }
 return {};
}
// Provider returns exact raw Git object payload bytes, not JSON metadata,
// rendered text, or reconstructed author/message fields. No network in core.
template<class PROVIDER,unsigned MAX_COMMITS,unsigned MAX_PARENTS=8>
class VERIFIER final {
 static_assert(MAX_COMMITS>0&&MAX_PARENTS>0);
 const PROVIDER& provider_;
 bool load(const char* id,KIND k,OBJECT& o)const noexcept {
 return TREE::oid(id)&&provider_.read(id,k,o)&&o.kind==k&&TREE::eq(o.oid,id)&&hash(o);
 }
 bool ancestor(const char* from,const char* target)const noexcept {
 // Fixed-capacity graph traversal. Missing objects or exhausted capacity
 // fail closed; no assumption that a truncated history is complete.
 char queue[MAX_COMMITS][41]{};unsigned count=1,head=0;
 for(unsigned j=0;j<41;++j)queue[0][j]=from[j];
 while(head<count){
 const char* id=queue[head++];OBJECT o{};
 if(!load(id,KIND::COMMIT,o))return false;
 auto c=parse<MAX_PARENTS>(o);if(!c.valid)return false;
 if(TREE::eq(id,target))return true;
 for(unsigned i=0;i<c.count;++i){
 bool seen=false;for(unsigned j=0;j<count;++j)if(TREE::eq(queue[j],c.parents[i]))seen=true;
 if(!seen){if(count==MAX_COMMITS)return false;for(unsigned j=0;j<41;++j)queue[count][j]=c.parents[i][j];++count;}
 }
 }
 return false;
 }
public:
 explicit constexpr VERIFIER(const PROVIDER&p)noexcept:provider_(p){}
 bool verify(const TREE::ENTRY&e)const noexcept {
 if(!TREE::entry_valid(e)||e.type==TREE::TYPE::TREE)return false;
 OBJECT o{};const auto k=e.type==TREE::TYPE::COMMIT?KIND::COMMIT:KIND::BLOB;
 if(!load(e.oid,k,o))return false;
 return k==KIND::BLOB||parse<MAX_PARENTS>(o).valid;
 }
 bool commit_tree(const char* commit,const char* root)const noexcept {
 OBJECT o{};if(!TREE::oid(root)||!load(commit,KIND::COMMIT,o))return false;
 auto c=parse<MAX_PARENTS>(o);return c.valid&&TREE::eq(c.tree,root);
 }
 bool ancestry(const char(&ids)[4][41])const noexcept {
 for(unsigned i=0;i<4;++i){if(!TREE::oid(ids[i]))return false;for(unsigned j=0;j<i;++j)if(TREE::eq(ids[i],ids[j]))return false;}
 OBJECT o{};if(!load(ids[3],KIND::COMMIT,o))return false;
 auto u=parse<MAX_PARENTS>(o);
 // Z,H,B,U ordered lanes; U must be exactly merge(B,H).
 return u.valid&&u.count==2&&TREE::eq(u.parents[0],ids[2])&&TREE::eq(u.parents[1],ids[1])&&
 ancestor(ids[1],ids[0])&&ancestor(ids[2],ids[0]);
 }
};
// Production entry point does not accept a generic boolean evidence stub.
template<U64 N,class PROVIDER,unsigned C,unsigned P,class STORE>
ATOMIC_CUSTODY::STATUS commit(const ATOMIC_CUSTODY::RECORD&r,const TREE::SNAPSHOT(&s)[4],
 U64(&workspace)[N],const VERIFIER<PROVIDER,C,P>& evidence,STORE& store) noexcept {
 return ATOMIC_CUSTODY::COMMIT(r,s,workspace,evidence,store);
}
}
