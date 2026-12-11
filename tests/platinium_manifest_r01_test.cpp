// SPDX-License-Identifier: 0BSD
#include "../shared/EPISOLGAMMABETA.hpp"
#if !defined(_WIN32) || !defined(_MSC_VER)
#error Native Windows MSVC required
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace {
using namespace GLONASS::PLATINIUM;
using namespace MANIFEST_R01;
constexpr unsigned CAP=2300, BYTES=400000;
static LANE<CAP> lanes[4];
static LEAF leaves[2199];
static Byte bytes[BYTES];
static U64 workspace[CAP];
constexpr const char* base="docs/evidence/PLATINIUM_PR445_R01/";
bool read(const char* name,U64&n)noexcept{
 char path[256]{};unsigned k=0;
 for(const char*p=base;*p;++p){if(k==255)return false;path[k++]=*p;}
 for(const char*p=name;*p;++p){if(k==255)return false;path[k++]=*p;}
 HANDLE h=CreateFileA(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 LARGE_INTEGER size{};BY_HANDLE_FILE_INFORMATION info{};DWORD got=0;
 bool ok=GetFileInformationByHandle(h,&info)&&!(info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))&&
 GetFileSizeEx(h,&size)&&size.QuadPart>0&&size.QuadPart<=BYTES;
 if(ok){n=static_cast<U64>(size.QuadPart);ok=ReadFile(h,bytes,static_cast<DWORD>(n),&got,nullptr)&&got==n;}
 if(!CloseHandle(h))ok=false;return ok;
}
bool pinned(const char* name,const char* oid)noexcept{
 U64 n=0;return read(name,n)&&FRESH_GitBlob::verify(bytes,n,oid,40);
}
}
int main(){
 U64 n=0,observations=0,trees=0;
 for(unsigned i=0;i<4;++i){
  if(!read(pins[i].file,n)||!ingest(lanes[i],bytes,n,i))return 1;
  if(ingest(lanes[i],bytes,n-1,i)||lanes[i].count)return 2;
  if(!ingest(lanes[i],bytes,n,i))return 3;
  bytes[0]^=1;if(ingest(lanes[i],bytes,n,i))return 4;bytes[0]^=1;
  if(!ingest(lanes[i],bytes,n,i))return 5;
  if(!TREE_HASH::verify_tree_ids(lanes[i].view(),workspace))return 6;
  observations+=lanes[i].count;trees+=lanes[i].count-lanes[i].leaves+1;
 }
 if(observations!=9072||trees!=368)return 7;
 if(!read("LEAF_INDEX.jsonl",n)||!index(leaves,bytes,n)||!reconcile_index(lanes,leaves))return 8;
 if(!pinned("CUSTODY.json",custody_oid)||!pinned("ZIPPER_UNION_RECONCILIATION_R01.json",report_oid))return 9;
 DELTA d{};if(!reconcile(lanes,d))return 10;
 // Same source snapshots; independent existing tree reconciliation contract.
 if(!TREE::forward(lanes[0].view(),lanes[1].view(),lanes[2].view(),lanes[3].view())||
 !TREE::reverse(lanes[0].view(),lanes[1].view(),lanes[2].view(),lanes[3].view())||
 !TREE::reverse(lanes[0].view(),lanes[2].view(),lanes[1].view(),lanes[3].view()))return 11;
 // Negative fixture: mutate one in-memory leaf identity without altering files.
 auto& u=lanes[3];U64 k=0;while(k<u.count&&u.entries[k].type!=TREE::TYPE::BLOB)++k;
 if(k==u.count)return 12;
 char saved=u.rows[k].oid[0];u.rows[k].oid[0]=saved=='0'?'1':'0';
 if(reconcile(lanes,d)||reconcile_index(lanes,leaves)||TREE_HASH::verify_tree_ids(u.view(),workspace))return 13;
 u.rows[k].oid[0]=saved;
 if(!reconcile(lanes,d)||!reconcile_index(lanes,leaves))return 14;
 // Modelgenic capacity is independent of repository leaf units.
 namespace E=GLONASS::EPISOLGAMMABETA;
 E::INPUT<4> physical{};physical.container=1;physical.revision=1;physical.protocol=1;physical.occupied_bp=54;
 for(unsigned i=0;i<5;++i){auto& l=physical.limits[i];l.axis=static_cast<E::AXIS>(i);l.unit=E::unit(l.axis);l.known=true;l.source=i+1;l.protocol=1;
 if(E::R::make(false,109,1,l.available)!=E::R::STATE::EXACT||E::R::make(false,2,1,l.per_pair)!=E::R::STATE::EXACT)return 15;}
 if(E::admit(physical,lanes).status!=E::STATUS::ADMITTED)return 16;
 physical.occupied_bp=55;if(E::admit(physical,lanes).status!=E::STATUS::EXCEEDS)return 17;
 physical.limits[0].known=false;if(E::admit(physical,lanes).status!=E::STATUS::HOLD)return 18;

 return 0;
}
