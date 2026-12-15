// SPDX-License-Identifier: 0BSD
#include "../hendecadi/DEKATONGUE_WINDOWS.hpp"
namespace R=SWE::HENDECADI;
namespace D=R::DEKATONGUE;
namespace C=D::CUSTODY;
namespace W=C::WINDOWS;
template<unsigned N> constexpr R::RECORD rec(const char (&s)[N]) noexcept{return {s,N-1};}
constexpr R::RECORD records[9]={
 rec("1|2|3|A|LONG|4|5|6"),rec("2|3|4|B|SHORT|5|6|7"),
 rec("3|4|5|C|LONG|6|7|8"),rec("4|5|6|D|SHORT|7|8|9"),
 rec("5|6|7|E|LONG|8|9|0"),rec("6|7|8|F|SHORT|9|0|1"),
 rec("7|8|9|G|LONG|0|1|2"),rec("8|9|0|H|SHORT|1|2|3"),
 rec("9|0|1|I|LONG|2|3|4")
};
bool join(const wchar_t* dir,const wchar_t* name,wchar_t (&out)[W::PATH_CAP]) noexcept {
 unsigned n=0;
 for(;dir[n];++n){if(n>=W::PATH_CAP-1)return false;out[n]=dir[n];}
 if(n>=W::PATH_CAP-1)return false;out[n++]=L'\\';
 for(unsigned j=0;name[j];++j){if(n>=W::PATH_CAP-1)return false;out[n++]=name[j];}
 out[n]=0;return true;
}
bool fresh(const wchar_t* root,const wchar_t* name,wchar_t (&out)[W::PATH_CAP]) noexcept {
 return join(root,name,out)&&CreateDirectoryW(out,nullptr)!=FALSE;
}
bool read(const wchar_t* path,char* data,DWORD cap,DWORD& got) noexcept {
 HANDLE f=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(f==INVALID_HANDLE_VALUE)return false;
 LARGE_INTEGER size{};
 bool ok=GetFileSizeEx(f,&size)&&size.QuadPart>=0&&size.QuadPart<=cap&&
 ReadFile(f,data,cap,&got,nullptr)&&got==size.QuadPart;
 const bool closed=CloseHandle(f)!=FALSE;return ok&&closed;
}
bool success(const wchar_t* root) noexcept {
 wchar_t dir[W::PATH_CAP]{},final[W::PATH_CAP]{},stage[W::PATH_CAP]{};
 if(!fresh(root,L"complete",dir)||!join(dir,L"dekatongue.tsv",final)||!join(dir,L"dekatongue.pending",stage))return false;
 W::STORE store(dir);C::MANIFEST m{};
 if(!C::publish(records,store,m)||!m.ready)return false;
 char data[32768]{};DWORD got=0;
 if(!read(final,data,sizeof(data),got)||got!=m.extent)return false;
 auto r=C::inspect(records,data,got);
 if(r.state!=C::STATE::EXACT||r.rows!=255||r.bytes!=got)return false;
 if(GetFileAttributesW(stage)!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)return false;
 W::STORE second(dir);C::MANIFEST rejected{};rejected.extent=777;
 if(C::publish(records,second,rejected)||rejected.ready||rejected.extent!=777)return false;
 char again[32768]{};DWORD n=0;
 if(!read(final,again,sizeof(again),n)||n!=got)return false;
 for(DWORD i=0;i<n;++i)if(again[i]!=data[i])return false;
 return true;
}
bool interrupted(const wchar_t* root) noexcept {
 wchar_t dir[W::PATH_CAP]{},stage[W::PATH_CAP]{},final[W::PATH_CAP]{};
 if(!fresh(root,L"interrupted",dir)||!join(dir,L"dekatongue.pending",stage)||!join(dir,L"dekatongue.tsv",final))return false;
 D::ROW row{};if(!D::serialize(records,1,row))return false;
 {
  W::STORE first(dir);if(!first.begin_new())return false;
  W::STORE competing(dir);if(competing.begin_new())return false;
  if(!first.append(D::HEADER,sizeof(D::HEADER)-1)||!first.append(row.data,row.size-1)||!first.flush_close())return false;
 }
 char data[32768]{};DWORD got=0;
 if(!read(stage,data,sizeof(data),got))return false;
 auto r=C::inspect(records,data,got);
 if(r.state!=C::STATE::VERIFIED_PREFIX||r.rows!=0||r.bytes!=sizeof(D::HEADER)-1)return false;
 W::STORE retry(dir);C::MANIFEST m{};
 if(C::publish(records,retry,m)||m.ready)return false;
 char again[32768]{};DWORD n=0;
 if(!read(stage,again,sizeof(again),n)||n!=got)return false;
 for(DWORD i=0;i<n;++i)if(again[i]!=data[i])return false;
 return GetFileAttributesW(final)==INVALID_FILE_ATTRIBUTES&&GetLastError()==ERROR_FILE_NOT_FOUND;
}
// Explicit operator-provisioned fresh external root; no cleanup or overwrite.
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 1;
 W::STORE guard(argv[1]);
 // Check admission without opening any file in the supplied root.
 const DWORD attr=GetFileAttributesW(argv[1]);
 if(attr==INVALID_FILE_ATTRIBUTES||!(attr&FILE_ATTRIBUTE_DIRECTORY)||(attr&FILE_ATTRIBUTE_REPARSE_POINT))return 2;
 return success(argv[1])&&interrupted(argv[1])?0:3;
}
