// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLATINIUM.hpp"
namespace GLONASS::PLATINIUM::TREE {
using U64=unsigned long long;
enum class MODE:unsigned { FILE=0100644, EXEC=0100755, LINK=0120000, DIRECTORY=0040000, SUBMODULE=0160000 };
enum class TYPE:unsigned char { BLOB,TREE,COMMIT };
struct ENTRY { const char* path; MODE mode; TYPE type; const char* oid; };
struct SNAPSHOT { const char* root; const ENTRY* entries; U64 count; };
constexpr bool eq(const char*a,const char*b) noexcept {
 if(!a||!b)return false;
 while(*a&&*a==*b){++a;++b;}return *a==*b;
}
constexpr bool oid(const char*s) noexcept {
 if(!s)return false;
 for(unsigned i=0;i<40;++i){char c=s[i];if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')))return false;}
 return s[40]==0;
}
constexpr bool path_valid(const char*s) noexcept {
 if(!s||!*s||*s=='/')return false;
 const char* start=s;
 for(;;++s){
 if(*s=='/'||!*s){auto n=s-start;if(n==0||(n==1&&start[0]=='.')||(n==2&&start[0]=='.'&&start[1]=='.'))return false;if(!*s)return true;start=s+1;}
 }
}
constexpr bool entry_valid(const ENTRY&e) noexcept {
 if(!path_valid(e.path)||!oid(e.oid))return false;
 switch(e.mode){
 case MODE::FILE:case MODE::EXEC:case MODE::LINK:return e.type==TYPE::BLOB;
 case MODE::DIRECTORY:return e.type==TYPE::TREE;
 case MODE::SUBMODULE:return e.type==TYPE::COMMIT;
 }return false;
}
constexpr const ENTRY* find(SNAPSHOT s,const char*p) noexcept {
 for(U64 i=0;i<s.count;++i)if(eq(s.entries[i].path,p))return &s.entries[i];return nullptr;
}
constexpr bool same(const ENTRY*a,const ENTRY*b) noexcept {
 if(!a||!b)return a==b;
 return eq(a->path,b->path)&&a->mode==b->mode&&a->type==b->type&&eq(a->oid,b->oid);
}
constexpr bool parent_of(const char*p,const char*c) noexcept {
 while(*p&&*p==*c){++p;++c;}return !*p&&*c=='/';
}
constexpr bool immediate_parent(const char*p,const char*c) noexcept {
 if(!parent_of(p,c))return false;
 while(*p){++p;++c;}++c;while(*c){if(*c=='/')return false;++c;}return true;
}
constexpr bool valid(SNAPSHOT s) noexcept {
 if(!oid(s.root)||(!s.entries&&s.count))return false;
 for(U64 i=0;i<s.count;++i){
 const auto&e=s.entries[i];if(!entry_valid(e))return false;
 bool nested=false,has_parent=false;for(const char*p=e.path;*p;++p)if(*p=='/')nested=true;
 for(U64 j=0;j<s.count;++j){if(i==j)continue;const auto&f=s.entries[j];
 if(!f.path)return false;
 if(eq(e.path,f.path))return false;
 if(immediate_parent(f.path,e.path)&&f.type==TYPE::TREE&&f.mode==MODE::DIRECTORY)has_parent=true;
 }
 if(nested&&!has_parent)return false;
 }return true;
}
constexpr bool equal(SNAPSHOT a,SNAPSHOT b) noexcept {
 if(!valid(a)||!valid(b)||a.count!=b.count||!eq(a.root,b.root))return false;
 for(U64 i=0;i<a.count;++i)if(!same(&a.entries[i],find(b,a.entries[i].path)))return false;return true;
}
// Directory object IDs change when descendants change; compare leaf states
// independently and verify directory/root identities with an external hasher.
constexpr bool leaf_same(const ENTRY*a,const ENTRY*b) noexcept {
 if(a&&a->type==TYPE::TREE)a=nullptr;if(b&&b->type==TYPE::TREE)b=nullptr;return same(a,b);
}
constexpr bool merge_path(SNAPSHOT z,SNAPSHOT h,SNAPSHOT b,SNAPSHOT u,const char*p) noexcept {
 auto a=find(z,p),x=find(h,p),y=find(b,p),v=find(u,p);
 if(leaf_same(x,a))return leaf_same(y,v);
 if(leaf_same(y,a)||leaf_same(x,y))return leaf_same(x,v);
 return false;
}
constexpr bool forward(SNAPSHOT z,SNAPSHOT h,SNAPSHOT b,SNAPSHOT u) noexcept {
 if(!valid(z)||!valid(h)||!valid(b)||!valid(u))return false;
 const SNAPSHOT all[]{z,h,b,u};
 for(auto s:all)for(U64 i=0;i<s.count;++i)if(!merge_path(z,h,b,u,s.entries[i].path))return false;
 return true;
}
// Reverse a disjoint leaf delta: restore the Z before-image where the
// removed lane changed, otherwise preserve U. Conflicting lanes fail closed.
constexpr bool reverse_path(SNAPSHOT z,SNAPSHOT keep,SNAPSHOT remove,SNAPSHOT u,const char*p) noexcept {
 auto a=find(z,p),k=find(keep,p),r=find(remove,p),v=find(u,p);
 if(!leaf_same(r,a)){if(!leaf_same(k,a)||!leaf_same(v,r))return false;return true;}
 return leaf_same(k,v);
}
constexpr bool reverse(SNAPSHOT z,SNAPSHOT keep,SNAPSHOT remove,SNAPSHOT u) noexcept {
 if(!forward(z,keep,remove,u))return false;
 const SNAPSHOT all[]{z,keep,remove,u};
 for(auto s:all)for(U64 i=0;i<s.count;++i)if(!reverse_path(z,keep,remove,u,s.entries[i].path))return false;
 return true;
}
// Hash verifier must independently recompute root AND every directory OID
// from canonical Git tree bytes, and authenticate leaf object bytes/IDs.
template<class VERIFIER> constexpr bool corroborate(SNAPSHOT z,SNAPSHOT h,SNAPSHOT b,SNAPSHOT u,const VERIFIER& v) noexcept {
 return forward(z,h,b,u)&&reverse(z,h,b,u)&&reverse(z,b,h,u)&&v.verify(z)&&v.verify(h)&&v.verify(b)&&v.verify(u);
}
}
