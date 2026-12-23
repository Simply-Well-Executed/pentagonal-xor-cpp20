// SPDX-License-Identifier: 0BSD
#include "../native/PRINTEXAS_FART_PDF.hpp"
namespace P=PRINTEXAS::FART_PDF;namespace F=P::F;namespace M=P::M;namespace A=P::A;
namespace X=PRINTEXAS::RX_DREAM;
bool witness(const F::TERMINAL& t,const X::PAGE& p,void* ctx) noexcept {
 const auto* expected=static_cast<const F::TERMINAL*>(ctx);
 return expected&&p.acquisition==31&&p.revision==2&&p.protocol==3&&p.calibration==4&&
 F::same_file_witness(t.original,expected->original);
}
bool authorize(const X::PAGE& p,const wchar_t*,void* ctx) noexcept {
 return ctx&&*static_cast<bool*>(ctx)&&p.acquisition==31;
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
 wchar_t bmp_path[F::ID_CAP]{},pdf_path[F::ID_CAP]{},root[MAX_PATH]{};
 DWORD n=GetTempPathW(MAX_PATH,root);if(!n||n>MAX_PATH-64)return 1;
 for(unsigned i=0;i<n;++i)bmp_path[i]=root[i];
 const wchar_t prefix[]=L"fart-pdf-";for(unsigned i=0;prefix[i];++i)bmp_path[n++]=prefix[i];
 FILETIME ft{};GetSystemTimeAsFileTime(&ft);F::U64 stamp=(F::U64(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
 for(unsigned i=0;i<16;++i)bmp_path[n++]=L"0123456789abcdef"[(stamp>>(60-4*i))&15ULL];
 for(unsigned i=0;i<n;++i)pdf_path[i]=bmp_path[i];
 const wchar_t b[]=L".bmp",p[]=L".pdf";for(unsigned i=0;i<5;++i){bmp_path[n+i]=b[i];pdf_path[n+i]=p[i];}
 unsigned char bmp[62]{};bmp[0]='B';bmp[1]='M';bmp[2]=62;bmp[10]=54;bmp[14]=40;bmp[18]=2;bmp[22]=1;bmp[26]=1;bmp[28]=24;
 const unsigned char raw[8]={11,12,13,21,22,23,0xfa,0xfb};
 for(unsigned i=0;i<8;++i)bmp[54+i]=raw[i];
 F::TERMINAL t{};F::BOUNDED_STREAM* stream=nullptr;
 if(F::BOUNDED_STREAM::create(bmp_path,62,&stream)!=S_OK||!stream)return 2;
 ULONG done=0;bool ok=stream->Write(bmp,62,&done)==S_OK&&done==62&&stream->seal_original(t.original)==S_OK;stream->Release();
 if(!ok)return 3;t.receipt={31,62,F::TRANSFER::COMPLETE,0};
 X::PAGE page{31,2,3,4,2,1};M::BUDGET budget;P::RECEIPT receipt{};bool approval=false;
 {
 A::SOURCE source;if(!source.open(budget,sizeof(P::R::BATCH)+4096,bmp_path,t,page,witness,&t))return 4;
 if(P::publish(budget,source,page,pdf_path,8192,authorize,&approval,receipt)||receipt.pdf.length)return 5;
 approval=true;
 if(P::publish(budget,source,page,pdf_path,4096,authorize,&approval,receipt)||
 P::publish(budget,source,page,bmp_path,8192,authorize,&approval,receipt))return 6;
 if(!P::publish(budget,source,page,pdf_path,8192,authorize,&approval,receipt)||receipt.pdf.length>8192)return 7;
 P::RECEIPT duplicate{};if(P::publish(budget,source,page,pdf_path,8192,authorize,&approval,duplicate)||duplicate.pdf.length)return 8;
 }
 if(budget.used()||!F::observe_original(bmp_path,62,t.original)||!F::observe_original(pdf_path,8192,receipt.pdf))return 9;
 HANDLE h=CreateFileW(pdf_path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return 10;
 unsigned char data[8192]{};DWORD got=0;ok=ReadFile(h,data,sizeof(data),&got,nullptr)&&got==receipt.pdf.length;
 if(!CloseHandle(h))ok=false;
 return ok&&check_pdf(data,got)?0:11;
}
