// SPDX-License-Identifier: 0BSD
#pragma once
// Isolated scalar graph from Strang's worked board example.
// Exact bounded classical arithmetic. No network, training or quantum claim.
namespace SWE::CISTIRN::COREAO_REVERSE_AD_R01 {
using U64=unsigned long long;
static_assert(sizeof(U64)==8);
inline constexpr U64 MAX=~U64{0},INPUT_MAX=16;
inline constexpr unsigned N=8;
enum class OP:unsigned { INPUT,CONSTANT,ADD,MUL };
struct NODE { OP op; unsigned left,right; };
inline constexpr NODE graph[N]={
 {OP::INPUT,0,0},{OP::INPUT,0,0},{OP::CONSTANT,0,0},
 {OP::MUL,0,0},{OP::MUL,3,0},{OP::MUL,2,1},
 {OP::ADD,0,5},{OP::MUL,4,6}
};
struct A_SEED { U64 x{},y{}; };
struct E_GRADIENT { U64 value{},dx{},dy{}; };
struct RECORD { A_SEED A{}; U64 primal[N]{},adjoint[N]{}; E_GRADIENT E{}; };
constexpr bool add(U64 a,U64 b,U64& out) noexcept {
 if(b>MAX-a)return false;
 out=a+b;return true;
}
constexpr bool mul(U64 a,U64 b,U64& out) noexcept {
 if(a&&b>MAX/a)return false;
 out=a*b;return true;
}
constexpr bool accumulate(U64& a,U64 seed,U64 factor) noexcept {
 U64 p{};
 return mul(seed,factor,p)&&add(a,p,a);
}
constexpr bool evaluate(A_SEED seed,RECORD& out) noexcept {
 if(seed.x>INPUT_MAX||seed.y>INPUT_MAX)return false;
 RECORD v{};v.A=seed;
 v.primal[0]=seed.x;v.primal[1]=seed.y;v.primal[2]=3;
 for(unsigned i=3;i<N;++i){
  const auto g=graph[i];
  if(g.left>=i||g.right>=i)return false;
  const U64 a=v.primal[g.left],b=v.primal[g.right];
  if(g.op==OP::ADD){if(!add(a,b,v.primal[i]))return false;}
  else if(g.op==OP::MUL){if(!mul(a,b,v.primal[i]))return false;}
  else return false;
 }
 v.adjoint[N-1]=1;
 for(unsigned i=N;i>3;){
  --i;const auto g=graph[i];const U64 s=v.adjoint[i];
  // Accumulate both edges even when both operands are the same node.
  if(g.op==OP::ADD){
   if(!accumulate(v.adjoint[g.left],s,1)||
      !accumulate(v.adjoint[g.right],s,1))return false;
  }else if(g.op==OP::MUL){
   if(!accumulate(v.adjoint[g.left],s,v.primal[g.right])||
      !accumulate(v.adjoint[g.right],s,v.primal[g.left]))return false;
  }else return false;
 }
 // adjoint[2] is an internal coefficient sensitivity, not a trainable input.
 v.E={v.primal[7],v.adjoint[0],v.adjoint[1]};
 out=v;return true;
}
constexpr bool same(const RECORD& a,const RECORD& b) noexcept {
 if(a.A.x!=b.A.x||a.A.y!=b.A.y||a.E.value!=b.E.value||
    a.E.dx!=b.E.dx||a.E.dy!=b.E.dy)return false;
 for(unsigned i=0;i<N;++i)
  if(a.primal[i]!=b.primal[i]||a.adjoint[i]!=b.adjoint[i])return false;
 return true;
}
// Deterministic replay comparison, not independent/authenticated evidence.
constexpr bool verify(A_SEED expected,const RECORD& observed) noexcept {
 RECORD candidate{};
 return evaluate(expected,candidate)&&same(candidate,observed);
}
constexpr bool board_fixture() noexcept {
 RECORD r{};
 if(!evaluate({2,3},r)||r.E.value!=88||r.E.dx!=140||r.E.dy!=24)return false;
 const U64 v[N]={2,3,3,4,8,9,11,88},a[N]={140,24,24,22,11,8,8,1};
 for(unsigned i=0;i<N;++i)if(r.primal[i]!=v[i]||r.adjoint[i]!=a[i])return false;
 const auto saved=r;
 if(evaluate({17,3},r)||!same(saved,r)||!verify({2,3},r))return false;
 r.adjoint[3]++;
 if(verify({2,3},r))return false;
 U64 marker=7;
 return !add(MAX,1,marker)&&marker==7&&!mul(MAX,2,marker)&&marker==7;
}
static_assert(board_fixture());
// Authored exhaustive fixture for a future approved native qualification.
// Deliberately not called by a static_assert with unmeasured compiler budget.
constexpr bool domain_fixture() noexcept {
 for(U64 x=0;x<=INPUT_MAX;++x)for(U64 y=0;y<=INPUT_MAX;++y){
  RECORD r{};
  if(!evaluate({x,y},r)||r.E.value!=x*x*x*(x+3*y)||
     r.E.dx!=4*x*x*x+9*x*x*y||r.E.dy!=3*x*x*x)return false;
 }
 return true;
}
inline constexpr bool NETWORK=false,QUANTUM=false,NATIVE_QUALIFIED=false,
 RELEASE_HOLD=true;
}
