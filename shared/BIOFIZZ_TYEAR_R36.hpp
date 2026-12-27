// SPDX-License-Identifier: 0BSD
#pragma once
// TYEAR R36: bounded exact arithmetic; no executable text, heap or code generation.
namespace GLONASS::BIOFIZZ::TYEAR {
using I=long long; using U=unsigned long long;
static_assert(sizeof(I)==8 && sizeof(U)==8);
inline constexpr I limit=4611686018427387903LL;
enum class Status:unsigned { PASS,HOLD,REJECTED };
struct Ratio { I n{}; U d{1}; };
constexpr U mag(I n) noexcept {return n<0?0ULL-static_cast<U>(n):static_cast<U>(n);}
constexpr U gcd(U a,U b) noexcept {while(b){const U t=a%b;a=b;b=t;}return a;}
constexpr Status admit(I n,U d,Ratio& out) noexcept {
 if(!d)return Status::REJECTED;
 const U g=gcd(mag(n),d), m=mag(n)/g, k=d/g;
 if(m>static_cast<U>(limit)||k>static_cast<U>(limit))return Status::HOLD;
 const I s=static_cast<I>(m);out={n<0?-s:s,k};return Status::PASS;
}
constexpr Status admit_unsigned(U n,Ratio& out) noexcept {
 if(n>static_cast<U>(limit))return Status::HOLD;
 return admit(static_cast<I>(n),1,out);
}
constexpr bool valid(Ratio a) noexcept {return a.d&&a.d<=static_cast<U>(limit)&&mag(a.n)<=static_cast<U>(limit)&&gcd(mag(a.n),a.d)==1;}
constexpr bool mul(I a,I b,I& out) noexcept {
 if(mag(a)>static_cast<U>(limit)||mag(b)>static_cast<U>(limit))return false;
 if(b&&mag(a)>static_cast<U>(limit)/mag(b))return false;
 out=a*b;return true;
}
constexpr bool add(I a,I b,I& out) noexcept {
 if(mag(a)>static_cast<U>(limit)||mag(b)>static_cast<U>(limit))return false;
 if((b>0&&a>limit-b)||(b<0&&a< -limit-b))return false;
 out=a+b;return true;
}
enum class Op:unsigned { LITERAL,INPUT,ADD,SUB,MUL,DIV };
constexpr Status arithmetic(Op op,Ratio a,Ratio b,Ratio& out) noexcept {
 if(!valid(a)||!valid(b))return Status::REJECTED;
 I n{},d{},x{},y{};
 if(op==Op::ADD||op==Op::SUB){
  const U g=gcd(a.d,b.d);
  const I ad=static_cast<I>(a.d/g),bd=static_cast<I>(b.d/g);
  if(!mul(a.n,bd,x)||!mul(b.n,ad,y)||!add(x,op==Op::SUB?-y:y,n))return Status::HOLD;
  const U h=gcd(mag(n),g);
  if(!mul(ad,static_cast<I>(b.d/h),d))return Status::HOLD;
  return admit(n/static_cast<I>(h),static_cast<U>(d),out);
 }
 if(op!=Op::MUL&&op!=Op::DIV)return Status::REJECTED;
 if(op==Op::DIV){
  if(!b.n)return Status::REJECTED;
  const I bd=static_cast<I>(b.d);
  b={b.n<0?-bd:bd,mag(b.n)};
 }
 const U g=gcd(mag(a.n),b.d),h=gcd(mag(b.n),a.d);
 if(!mul(a.n/static_cast<I>(g),b.n/static_cast<I>(h),n)||
    !mul(static_cast<I>(a.d/h),static_cast<I>(b.d/g),d))return Status::HOLD;
 return admit(n,static_cast<U>(d),out);
}
inline constexpr unsigned capacity=64, input_capacity=16;
struct Node {Op op{};unsigned a{},b{};Ratio literal{};};
struct Program {Node node[capacity]{};unsigned count{},inputs{};};
struct Receipt {unsigned nodes{},folded{},runtime_ops{};};
class Plan {
 Node code[capacity]{}; unsigned count{},inputs{},folded{};
 public:
 constexpr Status prepare(const Program& p) noexcept {
  if(!p.count||p.count>capacity||p.inputs>input_capacity)return Status::REJECTED;
  Plan t{};t.count=p.count;t.inputs=p.inputs;
  for(unsigned i=0;i<p.count;++i){
   Node q=p.node[i];
   if(q.op==Op::LITERAL){Ratio v{};const auto s=admit(q.literal.n,q.literal.d,v);if(s!=Status::PASS)return s;q.literal=v;}
   else if(q.op==Op::INPUT){if(q.a>=p.inputs)return Status::REJECTED;}
   else {
    if(static_cast<unsigned>(q.op)>static_cast<unsigned>(Op::DIV)||q.a>=i||q.b>=i)return Status::REJECTED;
    const auto l=t.code[q.a],r=t.code[q.b];
    if(q.op==Op::DIV&&r.op==Op::LITERAL&&!r.literal.n)return Status::REJECTED;
    if(l.op==Op::LITERAL&&r.op==Op::LITERAL){
     Ratio v{};const auto s=arithmetic(q.op,l.literal,r.literal,v);if(s!=Status::PASS)return s;
     q={Op::LITERAL,0,0,v};++t.folded;
    }
   }
   t.code[i]=q;
  }
  *this=t;return Status::PASS;
 }
 constexpr Status eval(const Ratio* values,unsigned n,Ratio& out,Receipt& receipt) const noexcept {
  if(!count||n!=inputs||(n&&!values))return Status::REJECTED;
  Ratio in[input_capacity]{},v[capacity]{};Receipt r{count,folded,0};
  for(unsigned i=0;i<n;++i){const auto s=admit(values[i].n,values[i].d,in[i]);if(s!=Status::PASS)return s;}
  for(unsigned i=0;i<count;++i){
   const auto q=code[i];
   if(q.op==Op::LITERAL)v[i]=q.literal;
   else if(q.op==Op::INPUT)v[i]=in[q.a];
   else {const auto s=arithmetic(q.op,v[q.a],v[q.b],v[i]);if(s!=Status::PASS)return s;++r.runtime_ops;}
  }
  out=v[count-1];receipt=r;return Status::PASS;
 }
};
constexpr Status eval(const Program& p,const Ratio* v,unsigned n,Ratio& out,Receipt& receipt) noexcept {
 Plan plan{};const auto s=plan.prepare(p);return s==Status::PASS?plan.eval(v,n,out,receipt):s;
}
// QUICKDRAW: multiply by a known nonzero denominator, retain the scale.
// Horner evaluates -10*r^2+100*r-100, then restore Q by dividing by r.
constexpr Program quickdraw_program() noexcept {
 Program p{};p.inputs=1;p.count=8;
 p.node[0]={Op::INPUT,0,0,{}};
 p.node[1]={Op::LITERAL,0,0,{-10,1}};
 p.node[2]={Op::LITERAL,0,0,{100,1}};
 p.node[3]={Op::MUL,1,0,{}};
 p.node[4]={Op::ADD,3,2,{}};
 p.node[5]={Op::MUL,4,0,{}};
 p.node[6]={Op::SUB,5,2,{}};
 p.node[7]={Op::DIV,6,0,{}};
 return p;
}
struct Witness {Ratio scale{},polynomial{},value{};Receipt receipt{};};
constexpr Status QUICKDRAW(Ratio r,Witness& out) noexcept {
 Witness w{};auto s=admit(r.n,r.d,w.scale);if(s!=Status::PASS)return s;
 if(!w.scale.n)return Status::REJECTED;
 s=eval(quickdraw_program(),&w.scale,1,w.value,w.receipt);if(s!=Status::PASS)return s;
 s=arithmetic(Op::MUL,w.value,w.scale,w.polynomial);if(s!=Status::PASS)return s;
 out=w;return Status::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
