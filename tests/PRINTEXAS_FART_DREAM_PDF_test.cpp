// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_FART_DREAM_PDF.hpp"
namespace S=PRINTEXAS::FART_DREAM_STAGE;namespace A=S::A;namespace F=PRINTEXAS::FART_RX;
namespace M=S::M;namespace D=S::D;namespace Q=D::R;namespace X=PRINTEXAS::RX_DREAM;
bool witness(const F::TERMINAL& t,const X::PAGE& p,void* ctx) noexcept {
 const auto* expected=static_cast<const F::TERMINAL*>(ctx);
 return expected&&p.acquisition==31&&p.revision==2&&p.protocol==3&&p.calibration==4&&
 F::same_file_witness(t.original,expected->original);
}
namespace O=PRINTEXAS::FART_DREAM_OUTPUT;namespace P=PRINTEXAS::FART_DREAM_PDF;
// Fixture authorization and terminal labels are synthetic only.
bool authorize(const X::PAGE& page,const wchar_t*,void* p) noexcept {
 return p&&*static_cast<bool*>(p)&&page.acquisition==31&&page.width==2&&page.height==1;
}
bool completed(const O::RECEIPT& r,void* p) noexcept {
 return p&&*static_cast<bool*>(p)&&r.page.acquisition==31&&r.page.revision==2&&
 r.photon==2&&r.ordinal==2&&r.completion==16&&r.rgb.length==6;
}
bool at(const unsigned char* p,unsigned n,unsigned i,const char* s) noexcept {
 for(unsigned j=0;s[j];++j){if(i>=n||p[i++]!=static_cast<unsigned char>(s[j]))return false;}return true;
}
unsigned find(const unsigned char* p,unsigned n,unsigned start,const char* s) noexcept {
 for(unsigned i=start;i<n;++i)if(at(p,n,i,s))return i;return n;
}
bool decimal(const unsigned char* p,unsigned n,unsigned& i,unsigned& value) noexcept {
 unsigned v=0,begin=i;
 while(i<n&&p[i]>='0'&&p[i]<='9'){unsigned d=p[i++]-'0';if(v>(~0u-d)/10)return false;v=v*10+d;}
 if(i==begin)return false;value=v;return true;
}
// Independent restricted-format oracle; parses actual bytes and offsets,
// not the writer's offsets or its generated receipt.
bool check_pdf(const unsigned char* p,unsigned n) noexcept {
 if(n<32||!at(p,n,0,"%PDF-1.4\n")||!at(p,n,n-6,"%%EOF\n"))return false;
 unsigned start=find(p,n,0,"startxref\n"),x=0;
 if(start==n)return false;start+=10;
 if(!decimal(p,n,start,x)||!at(p,n,x,"xref\n0 6\n0000000000 65535 f \n"))return false;
 unsigned cursor=x+29;
 unsigned offsets[6]{};
 for(unsigned i=1;i<=5;++i){
  unsigned begin=cursor;if(!decimal(p,n,cursor,offsets[i])||cursor-begin!=10||!at(p,n,cursor," 00000 n \n"))return false;
  cursor+=10;char marker[]={char('0'+i),' ','0',' ','o','b','j','\n',0};
  if(offsets[i]>=x||(i>1&&offsets[i]<=offsets[i-1])||!at(p,n,offsets[i],marker))return false;
 }
 if(!at(p,n,cursor,"trailer\n"))return false;
 unsigned image=find(p,n,offsets[4]," /Length 6 >>\nstream\n");
 if(image>=offsets[5])return false;image+=21;
 const unsigned char expected[6]={13,12,11,23,22,21};
 if(image+6>=n)return false;
 for(unsigned i=0;i<6;++i)if(p[image+i]!=expected[i])return false;
 if(!at(p,n,image+6,"\nendstream\nendobj\n"))return false;
 unsigned content=find(p,n,offsets[5],"stream\n");
 if(content>=x)return false;content+=7;
 return at(p,n,content,"q\n2 0 0 1 0 0 cm\n/Im0 Do\nQ\nendstream\nendobj\n");
}
int main(){
 wchar_t path[F::ID_CAP]{},rgb_path[F::ID_CAP]{},pdf_path[F::ID_CAP]{},bad_path[F::ID_CAP]{},root[MAX_PATH]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>MAX_PATH-64)return 1;
 for(unsigned i=0;i<n;++i)path[i]=root[i];
 const wchar_t prefix[]=L"fart-two-";for(unsigned i=0;prefix[i];++i)path[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);F::U64 stamp=(F::U64(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)path[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 for(unsigned i=0;i<n;++i)rgb_path[i]=pdf_path[i]=bad_path[i]=path[i];
 const wchar_t ext[]=L".bmp",rgb_ext[]=L".rgb",pdf_ext[]=L".pdf",bad_ext[]=L".bad";
 for(unsigned i=0;i<5;++i){path[n+i]=ext[i];rgb_path[n+i]=rgb_ext[i];pdf_path[n+i]=pdf_ext[i];bad_path[n+i]=bad_ext[i];}
 unsigned char bmp[62]{};bmp[0]='B';bmp[1]='M';bmp[2]=62;bmp[10]=54;bmp[14]=40;bmp[18]=2;bmp[22]=1;bmp[26]=1;bmp[28]=24;
 const unsigned char raw[8]={11,12,13,21,22,23,0xfa,0xfb};
 for(unsigned i=0;i<8;++i)bmp[54+i]=raw[i];
 F::TERMINAL t{};F::BOUNDED_STREAM* stream=nullptr;
 if(F::BOUNDED_STREAM::create(path,62,&stream)!=S_OK||!stream)return 2;
 ULONG done=0;bool ok=stream->Write(bmp,62,&done)==S_OK&&done==62&&stream->seal_original(t.original)==S_OK;stream->Release();
 if(!ok)return 3;t.receipt={31,62,F::TRANSFER::COMPLETE,0};
 X::PAGE page{31,2,3,4,2,1};M::BUDGET budget;bool approval=true;O::RECEIPT receipt{};P::RECEIPT pdf{};
 {
 A::SOURCE source;if(!source.open(budget,sizeof(S::R::BATCH)+4096,path,t,page,witness,&t))return 4;
 D::P::SIGNAL signal{};signal.identity=1;signal.island=2;signal.workload=3;signal.protocol=3;signal.revision=2;
 signal.source_receipt=31;signal.resource_receipt=4;signal.pool_generation=1;signal.bus_width=1;
 if(!signal.measured.ADD(6))return 5;
 OCEANSTREAM::DREAM::WITNESS counted{};counted.state=OCEANSTREAM::DREAM::STATE::COUNTED;counted.signal=signal;
 auto session=D::START<3>(counted);auto pool=Q::INITIAL<2>({3,0,1});O::OUTPUT dest;
 if(!dest.open(budget,page,rgb_path,authorize,&approval))return 17;
 if(dest.finish(session,pool,16,completed,&approval,receipt))return 18;
 for(unsigned i=0;i<2;++i){
  auto p=signal;p.identity=i+1;p.resource_receipt=4+i;p.pool_generation=pool.generation;p=D::P::PREPARE(p,3,3);
  auto req=D::P::REQUEST(p);if(!req.valid||Q::RESERVE(pool,req.request)!=Q::RESULT::ACCEPTED)return 6;
  Q::EVIDENCE e{p.identity,2,3,3,2,10+i*4,Q::PHASE::ACTIVE,true};
  if(Q::TRANSITION(pool,e,pool.generation)!=Q::RESULT::ACCEPTED)return 7;
  D::SEGMENT seg{};seg.reservation=p;seg.predecessor=i;seg.ordinal=i+1;seg.epoch=i+1;seg.light=19+i;
  if(!seg.offset.ADD(i*3))return 8;
  if(i&&S::stage(budget,source,session,seg,pool,0,1)!=D::STATE::CONTRADICTION)return 9;
  if(S::stage(budget,source,session,seg,pool,i,1)!=D::STATE::ACTIVE)return 10;
  D::CREDIT credit{p.identity,seg.epoch,11+i*4,3,3,true};
  if(dest.transmit(session,pool,credit)!=D::STATE::TAIL)return 11;
  e.receipt=12+i*4;e.next=Q::PHASE::RELEASED;
  if(Q::TRANSITION(pool,e,pool.generation)!=Q::RESULT::ACCEPTED)return 12;
  if(D::TAIL(session,pool,e.receipt)!=(i?D::STATE::COMPLETE:D::STATE::HOLD))return 13;
 }
 if(!dest.finish(session,pool,16,completed,&approval,receipt)||receipt.rgb.length!=6)return 14;
 // Authenticated but wrong bytes must not be substituted by original RGB.
 auto wrong=receipt;F::BOUNDED_STREAM* bad=nullptr;
 const unsigned char mismatch[6]={13,12,11,23,22,20};
 if(F::BOUNDED_STREAM::create(bad_path,6,&bad)!=S_OK||!bad)return 19;
 ULONG written=0;bool saved=bad->Write(mismatch,6,&written)==S_OK&&written==6&&bad->seal_original(wrong.rgb)==S_OK;bad->Release();
 if(!saved||P::publish(budget,source,bad_path,wrong,pdf_path,8192,completed,authorize,&approval,pdf)||pdf.pdf.length||
 GetFileAttributesW(pdf_path)!=INVALID_FILE_ATTRIBUTES||GetLastError()!=ERROR_FILE_NOT_FOUND)return 20;
 approval=false;
 if(P::publish(budget,source,rgb_path,receipt,pdf_path,8192,completed,authorize,&approval,pdf))return 21;
 approval=true;
 if(!P::publish(budget,source,rgb_path,receipt,pdf_path,8192,completed,authorize,&approval,pdf))return 22;
 P::RECEIPT duplicate{};
 if(P::publish(budget,source,rgb_path,receipt,pdf_path,8192,completed,authorize,&approval,duplicate)||duplicate.pdf.length)return 23;
 }
 if(budget.used()||!F::observe_original(path,62,t.original)||!F::observe_original(rgb_path,6,receipt.rgb)||
 !F::observe_original(pdf_path,8192,pdf.pdf))return 16;
 HANDLE h=CreateFileW(pdf_path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 24;
 unsigned char data[8192]{};DWORD got=0;ok=ReadFile(h,data,sizeof(data),&got,nullptr)&&got==pdf.pdf.length;
 if(!CloseHandle(h))ok=false;if(!ok||!check_pdf(data,got))return 25;
 // Direct parser tests use new files only, with actual valid spool held open.
 HANDLE rgb=CreateFileW(rgb_path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(rgb==INVALID_HANDLE_VALUE)return 26;
 unsigned xref=find(data,got,0,"startxref\n"),image=find(data,got,0," /Length 6 >>\nstream\n");
 if(xref==got||image==got){CloseHandle(rgb);return 27;}
 // Mutate independent copies: xref target, raw RGB, and declared image length.
 unsigned positions[]={xref+10,image+21,image+9};
 for(unsigned i=0;i<3;++i){
  wchar_t mutated[F::ID_CAP]{};unsigned k=0;while(pdf_path[k]){mutated[k]=pdf_path[k];++k;}
  mutated[k++]=L'.';mutated[k++]=wchar_t(L'0'+i);
  unsigned pos=positions[i];if(pos>=got){CloseHandle(rgb);return 28;}
  unsigned char prior=data[pos];data[pos]^=1;
  F::BOUNDED_STREAM* changed=nullptr;
  if(F::BOUNDED_STREAM::create(mutated,got,&changed)!=S_OK||!changed){CloseHandle(rgb);return 29;}
  ULONG written=0;F::FILE_WITNESS sealed{};
  bool saved=changed->Write(data,got,&written)==S_OK&&written==got&&changed->seal_original(sealed)==S_OK;changed->Release();data[pos]=prior;
  if(!saved||PRINTEXAS::FART_PDF_VERIFY::observe(mutated,8192,sealed,rgb,page)){CloseHandle(rgb);return 30;}
 }
 if(!CloseHandle(rgb))return 31;
 // Exact same prefix plus a trailing byte, or one missing byte, must
 // fail even when the candidate PDF's own witness is valid.
 const unsigned char expected[7]={13,12,11,23,22,21,0x5a};
 for(unsigned i=0;i<2;++i){
  wchar_t wrong_extent[F::ID_CAP]{};unsigned k=0;while(rgb_path[k]){if(k>=F::ID_CAP-3)return 32;wrong_extent[k]=rgb_path[k];++k;}
  wrong_extent[k++]=L'.';wrong_extent[k++]=wchar_t(L'0'+i);
  unsigned n=i?7:5;
  F::BOUNDED_STREAM* changed=nullptr;F::FILE_WITNESS evidence{};ULONG written=0;
  if(F::BOUNDED_STREAM::create(wrong_extent,n,&changed)!=S_OK||!changed)return 33;
  bool saved=changed->Write(expected,n,&written)==S_OK&&written==n&&changed->seal_original(evidence)==S_OK;
  changed->Release();if(!saved)return 34;
  HANDLE wrong=CreateFileW(wrong_extent,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(wrong==INVALID_HANDLE_VALUE)return 35;
  bool rejected=!PRINTEXAS::FART_PDF_VERIFY::observe(pdf_path,8192,pdf.pdf,wrong,page);
  if(!CloseHandle(wrong)||!rejected)return 36;
 }
 return F::observe_original(rgb_path,6,receipt.rgb)&&F::observe_original(pdf_path,8192,pdf.pdf)?0:37;
}
