/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error OCTANE requires Windows AMD64 MSVC
#endif
#define NOMINMAX
#include <windows.h>
#include "../shared/BIOFIZZ/BIOFIZZ_TYEAR_R39.hpp"
namespace D=GLONASS::BIOFIZZ::TYEAR_R39;
using U=D::U;using I=D::I;using O=D::Op;using S=D::Status;
constexpr unsigned cases=64, iterations=256, repeats=5;
struct Case {D::Ratio a,b,want;O op;};
U gcd(U a,U b) noexcept {while(b){U r=a%b;a=b;b=r;}return a;}
D::Ratio oracle(I a,I b,O op) noexcept {
 I n=0,d=1;
 switch(op){
 case O::ADD:n=a*11+b*7;d=77;break;
 case O::SUB:n=a*11-b*7;d=77;break;
 case O::MUL:n=a*b;d=77;break;
 case O::DIV:n=a*11;d=b*7;break;
 default:return {};
 }
 if(d<0){n=-n;d=-d;}
 const U g=gcd(static_cast<U>(n<0?-n:n),static_cast<U>(d));
 return {n/static_cast<I>(g),static_cast<U>(d)/g};
}
bool same(D::Ratio a,D::Ratio b) noexcept{return a.n==b.n&&a.d==b.d;}
bool emit(const char* s) noexcept {
 DWORD n=0,w=0;while(s[n])++n;
 const HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
 return h&&h!=INVALID_HANDLE_VALUE&&WriteFile(h,s,n,&w,nullptr)&&w==n;
}
bool number(U x) noexcept {
 char b[21]{};unsigned n=20;
 do{b[--n]=static_cast<char>('0'+x%10);x/=10;}while(x);
 return emit(b+n);
}
__declspec(noinline) bool run(const Case* input,D::Policy policy,U count,U& checksum) noexcept {
 U hash=0;
 for(U i=0;i<count;++i){
  const auto& f=input[i%cases];
  D::Context c{7,8,i+1,D::Kind::SCALAR,policy};D::Ratio out{};D::Receipt r{};
  if(D::eval(c,f.op,f.a,f.b,out,r)!=S::PASS||!same(out,f.want)||
   r.route!=(policy==D::Policy::AUTO?D::Route::DAGGER:D::Route::JIE_WIDE))return false;
  hash=(hash*1099511628211ULL)^static_cast<U>(out.n)^out.d;
 }
 checksum=hash;return true;
}
bool sample(const Case* input,D::Policy p,unsigned rep,U freq,U expected) noexcept {
 LARGE_INTEGER a{},b{};U check=0;
 if(!QueryPerformanceCounter(&a)||!run(input,p,iterations,check)||!QueryPerformanceCounter(&b)||
  b.QuadPart<a.QuadPart||check!=expected)return false;
 return emit("OCTANE|SAMPLE|route=")&&emit(p==D::Policy::AUTO?"DAGGER":"INDUCED_JIE")&&
 emit("|repeat=")&&number(rep)&&emit("|operations=")&&number(iterations)&&
 emit("|ticks=")&&number(static_cast<U>(b.QuadPart-a.QuadPart))&&
 emit("|frequency=")&&number(freq)&&emit("|checksum=")&&number(check)&&emit("\n");
}
int main(){
 Case input[cases]{};
 for(unsigned i=0;i<cases;++i){
  const I a=static_cast<I>(i%17)-8;
  I b=static_cast<I>((i*7)%19)-9;if(!b)b=1;
  const auto op=static_cast<O>(2+i%4);
  input[i]={{a,7},{b,11},oracle(a,b,op),op};
 }
 LARGE_INTEGER f{};if(!QueryPerformanceFrequency(&f)||f.QuadPart<=0)return 1;
 U a=0,b=0;
 if(!run(input,D::Policy::AUTO,iterations,a)||!run(input,D::Policy::INDUCE_JIE,iterations,b)||a!=b)return 2;
 for(unsigned i=0;i<repeats;++i){
  const auto first=i%2?D::Policy::INDUCE_JIE:D::Policy::AUTO;
  const auto second=i%2?D::Policy::AUTO:D::Policy::INDUCE_JIE;
  if(!sample(input,first,i,static_cast<U>(f.QuadPart),a)||
     !sample(input,second,i,static_cast<U>(f.QuadPart),a))return 3;
 }
 return emit("OCTANE|BENCHMARK_COMPLETE|PAIRED_SAMPLES=5|RELEASE=HOLD\n")?0:4;
}
