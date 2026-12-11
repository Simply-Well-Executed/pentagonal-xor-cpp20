// SPDX-License-Identifier: 0BSD
#include "../shared/PLATINIUM_OBJECT_EVIDENCE.hpp"
namespace {
using namespace GLONASS::PLATINIUM;
using namespace OBJECT_EVIDENCE;
struct RAW { Byte b[512]{}; U64 n{}; char id[41]{}; };
constexpr void append(RAW& r,const char* p) noexcept {while(*p&&r.n<512)r.b[r.n++]=static_cast<Byte>(*p++);}
constexpr bool seal(RAW&r,KIND k)noexcept{
 SHA1 s;Digest d{};if(!TREE_HASH::text(s,k==KIND::COMMIT?"commit ":"blob ")||!TREE_HASH::decimal(s,r.n)||!TREE_HASH::byte(s,0)||!s.update(r.b,r.n)||!s.finish(d))return false;
 constexpr char hex[]="0123456789abcdef";for(unsigned i=0;i<20;++i){r.id[2*i]=hex[d.b[i]>>4];r.id[2*i+1]=hex[d.b[i]&15];}return true;
}
constexpr char root[]="4b825dc642cb6eb9a060e54bf8d69288fbee4904";
constexpr RAW make(const char*a=nullptr,const char*b=nullptr,const char*message="test")noexcept{
 RAW r{};append(r,"tree ");append(r,root);append(r,"\n");if(a){append(r,"parent ");append(r,a);append(r,"\n");}if(b){append(r,"parent ");append(r,b);append(r,"\n");}
 append(r,"author A <a@example.invalid> 0 +0000\ncommitter A <a@example.invalid> 0 +0000\n\n");append(r,message);seal(r,KIND::COMMIT);return r;
}
struct PROVIDER{
 RAW z=make(),h=make(z.id,nullptr,"H"),b=make(z.id,nullptr,"B"),u=make(b.id,h.id,"U");
 bool missing=false,tampered=false;
 RAW altered{};
 bool read(const char*id,KIND k,OBJECT&out)const noexcept{
 if(k==KIND::BLOB){if(TREE::eq(id,"ce013625030ba8dba906f756967f9e9ca394464a")){out={k,id,FRESH_GitBlob::hello,6};return true;}return false;}
 const RAW* all[]{&z,&h,&b,&u};for(auto p:all)if(TREE::eq(id,p->id)){if(missing&&p==&z)return false;out={k,p->id,p->b,p->n};if(tampered&&p==&u)out.size--;return true;}return false;
 }
};
void ids(const PROVIDER&p,char(&a)[4][41])noexcept{const RAW* r[]{&p.z,&p.h,&p.b,&p.u};for(unsigned i=0;i<4;++i)for(unsigned j=0;j<41;++j)a[i][j]=r[i]->id[j];}
static_assert(hash({KIND::BLOB,"ce013625030ba8dba906f756967f9e9ca394464a",FRESH_GitBlob::hello,6}));
static_assert(!hash({KIND::BLOB,"ce013625030ba8dba906f756967f9e9ca394464a",FRESH_GitBlob::hello,5}));
}
int main(){
 PROVIDER p{};char a[4][41]{};ids(p,a);VERIFIER<PROVIDER,8> v(p);
 if(!v.ancestry(a)||!v.commit_tree(p.u.id,root))return 1;
 if(v.commit_tree(p.u.id,p.z.id))return 2;
 if(!v.verify({"hello",TREE::MODE::FILE,TREE::TYPE::BLOB,"ce013625030ba8dba906f756967f9e9ca394464a"}))return 3;
 if(v.verify({"hello",TREE::MODE::FILE,TREE::TYPE::BLOB,root}))return 4;
 if(!v.verify({"sub",TREE::MODE::SUBMODULE,TREE::TYPE::COMMIT,p.h.id}))return 5;
 p.missing=true;if(v.ancestry(a))return 6;p.missing=false;
 p.tampered=true;if(v.ancestry(a))return 7;p.tampered=false;
 VERIFIER<PROVIDER,1> tiny(p);if(tiny.ancestry(a))return 8;
 p.u=make(p.h.id,p.b.id,"swapped");ids(p,a);if(v.ancestry(a))return 9;
 auto malformed=make();malformed.b[0]='X';if(!seal(malformed,KIND::COMMIT)||parse<8>({KIND::COMMIT,malformed.id,malformed.b,malformed.n}).valid)return 10;
 return 0;
}
