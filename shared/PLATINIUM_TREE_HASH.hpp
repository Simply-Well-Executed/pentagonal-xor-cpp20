// SPDX-License-Identifier: 0BSD
#pragma once
#include "PLATINIUM_TREE.hpp"
#include "../include/FRESH_GitBlob_SHA1.hpp"

namespace GLONASS::PLATINIUM::TREE_HASH {
using namespace TREE;
using FRESH_GitBlob::Byte;
using FRESH_GitBlob::Digest;
using FRESH_GitBlob::SHA1;

// Git uses unsigned byte ordering, with a virtual '/' after tree names.
// No Unicode normalization, locale collation or text transcoding.
constexpr const char* basename(const char* p) noexcept {
 const char* b=p;for(;*p;++p)if(*p=='/')b=p+1;return b;
}
constexpr U64 length(const char* p) noexcept {
 U64 n=0;while(p[n])++n;return n;
}
constexpr const char* mode_text(MODE m) noexcept {
 switch(m){
 case MODE::FILE:return "100644";
 case MODE::EXEC:return "100755";
 case MODE::LINK:return "120000";
 case MODE::DIRECTORY:return "40000";
 case MODE::SUBMODULE:return "160000";
 }return nullptr;
}
constexpr bool before(const ENTRY&a,const ENTRY&b) noexcept {
 const char*x=basename(a.path),*y=basename(b.path);
 while(*x&&*y&&static_cast<Byte>(*x)==static_cast<Byte>(*y)){++x;++y;}
 const unsigned u=*x?static_cast<Byte>(*x):(a.type==TYPE::TREE?47u:0u);
 const unsigned v=*y?static_cast<Byte>(*y):(b.type==TYPE::TREE?47u:0u);
 return u<v;
}
constexpr bool child(const char* parent,const char* path) noexcept {
 if(!parent){for(;*path;++path)if(*path=='/')return false;return true;}
 return immediate_parent(parent,path);
}
constexpr bool byte(SHA1& s,Byte b) noexcept{return s.update(&b,1);}
constexpr bool text(SHA1& s,const char* p) noexcept {
 for(;*p;++p)if(!byte(s,static_cast<Byte>(*p)))return false;return true;
}
constexpr bool decimal(SHA1& s,U64 n) noexcept {
 Byte d[20]{};unsigned k=0;
 do{d[k++]=static_cast<Byte>(48+n%10);n/=10;}while(n);
 while(k)if(!byte(s,d[--k]))return false;return true;
}
constexpr bool write_entry(SHA1& s,const ENTRY& e) noexcept {
 if(!entry_valid(e))return false;
 if(!text(s,mode_text(e.mode))||!byte(s,32)||!text(s,basename(e.path))||!byte(s,0))return false;
 for(unsigned j=0;j<40;j+=2){
 int a=FRESH_GitBlob::nibble(e.oid[j]),b=FRESH_GitBlob::nibble(e.oid[j+1]);
 if(a<0||b<0||!byte(s,static_cast<Byte>(16*a+b)))return false;
 }return true;
}
// Caller supplies workspace for child indices; never mutates the source.
// parent == nullptr selects root. All paths must be validated first.
template<U64 CAPACITY> constexpr bool hash_directory_validated(
 SNAPSHOT s,const char* parent,Digest& out,U64 (&order)[CAPACITY]) noexcept {
 static_assert(CAPACITY>0);
 U64 count=0,size=0;
 for(U64 i=0;i<s.count;++i){
 const ENTRY&e=s.entries[i];if(!child(parent,e.path))continue;
 if(count==CAPACITY)return false;
 U64 m=length(mode_text(e.mode)),n=length(basename(e.path));
 if(n>FRESH_GitBlob::max_bytes-m-22)return false;
 U64 add=m+n+22;
 if(add>FRESH_GitBlob::max_bytes-size)return false;
 size+=add;order[count++]=i;
 }
 for(U64 i=1;i<count;++i){U64 k=order[i],j=i;
 while(j&&before(s.entries[k],s.entries[order[j-1]])){order[j]=order[j-1];--j;}order[j]=k;}
 SHA1 sha;
 if(!text(sha,"tree ")||!decimal(sha,size)||!byte(sha,0))return false;
 for(U64 i=0;i<count;++i)if(!write_entry(sha,s.entries[order[i]]))return false;
 return sha.finish(out);
}
template<U64 CAPACITY> constexpr bool hash_directory(
 SNAPSHOT s,const char* parent,Digest& out,U64 (&order)[CAPACITY]) noexcept {
 if(!valid(s))return false;
 if(parent){auto p=find(s,parent);if(!p||p->type!=TYPE::TREE)return false;}
 return hash_directory_validated(s,parent,out,order);
}
// Recompute every tree's identity from immediate children, then root.
// Does not fetch or authenticate blob contents or submodule commits.
template<U64 CAPACITY> constexpr bool verify_tree_ids(SNAPSHOT s,U64 (&order)[CAPACITY]) noexcept {
 if(!valid(s))return false;
 Digest d{};
 for(U64 i=0;i<s.count;++i){
 const auto&e=s.entries[i];if(e.type!=TYPE::TREE)continue;
 if(!hash_directory_validated(s,e.path,d,order)||!FRESH_GitBlob::matches(d,e.oid,40))return false;
 }
 return hash_directory_validated(s,nullptr,d,order)&&FRESH_GitBlob::matches(d,s.root,40);
}
template<U64 CAPACITY,class LEAF_VERIFIER>
constexpr bool verify(SNAPSHOT s,U64 (&order)[CAPACITY],const LEAF_VERIFIER& leaves) noexcept {
 if(!verify_tree_ids(s,order))return false;
 for(U64 i=0;i<s.count;++i)if(s.entries[i].type!=TYPE::TREE&&!leaves.verify(s.entries[i]))return false;
 return true;
}
}
