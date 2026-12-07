// SPDX-License-Identifier: 0BSD
#pragma once
#include "THAILON_LOT03.hpp"
#include "../../shared/BOOLEANSTAR.hpp"
#include "../../shared/NETWORK_PRIME.hpp"
namespace PUTINITOGETHER_ISA {
using namespace GOLDENFOLD;
namespace B=swe::geometry::booleanstar;
namespace N=SWE::NETWORK_PRIME;
enum class Status { hold, ready, invalid };
enum class Op:unsigned { nop,load,add,sub,mul,div_exact,mod,bit_and,bit_or,bit_xor,bit_not,nand,nor,xnor,xand,flip,flop,vista_raw,vista_power,vista_word,ting,tong,ping,fold,seal,unseal,symbol,inverse_symbol,xorp,quaran,quaram,quaren };
struct Result { Status status; U value; };
constexpr Result eval(Op op,U a,U b,U m,bool present=true) noexcept {
 if((m!=65535ULL&&m!=16777215ULL&&m!=4294967295ULL)||a>m)return {Status::invalid,0};
 if(op==Op::nop)return {Status::ready,a};
 if(!present)return {Status::hold,0};
 if(b>m)return {Status::invalid,0};
 U v=0;
 switch(op){
 case Op::load:v=b;break;
 case Op::add:if(b>m-a)return {Status::invalid,0};v=a+b;break;
 case Op::sub:if(b>a)return {Status::invalid,0};v=a-b;break;
 case Op::mul:if(b&&a>m/b)return {Status::invalid,0};v=a*b;break;
 case Op::div_exact:if(!b||a%b)return {Status::invalid,0};v=a/b;break;
 case Op::mod:if(!b)return {Status::invalid,0};v=a%b;break;
 case Op::bit_and:v=a&b;break;case Op::bit_or:v=a|b;break;
 case Op::bit_xor:case Op::flip:case Op::flop:v=a^b;break;
 case Op::bit_not:v=m^a;break;case Op::nand:v=m^(a&b);break;
 case Op::nor:v=m^(a|b);break;case Op::xnor:v=m^(a^b);break;
 case Op::xand:for(unsigned i=0;i<32;++i)if((m>>i)&1ULL){auto r=B::evaluate(B::OP::XAND,(a>>i)&1ULL,(b>>i)&1ULL);if(r.status!=B::STATUS::READY)return {Status::hold,0};if(r.value)v|=1ULL<<i;}break;
 case Op::vista_raw:v=a;break;
 case Op::vista_power:if(a>=4)return {Status::invalid,0};v=N::VISTA::POWER(static_cast<unsigned>(a),static_cast<unsigned>(b));break;
 case Op::vista_word:if(a>=256)return {Status::invalid,0};v=N::VISTA::WORD(static_cast<unsigned>(a),static_cast<unsigned>(b));break;
 case Op::ting:case Op::tong:case Op::ping:if(a>=256||b>=2)return {Status::invalid,0};
 if(op==Op::ting)v=N::HEXAGONAL_XOR::TING(static_cast<unsigned>(a),static_cast<unsigned>(b));else if(op==Op::tong)v=N::HEXAGONAL_XOR::TONG(static_cast<unsigned>(a),static_cast<unsigned>(b));else v=N::HEXAGONAL_XOR::PING(static_cast<unsigned>(a),static_cast<unsigned>(b));if(v>=256)return {Status::invalid,0};break;
 case Op::fold:if(a>=256||b<1||b>4)return {Status::invalid,0};v=N::DUTCH_FOLD::FOLD(static_cast<unsigned>(a),static_cast<unsigned>(b));break;
 case Op::seal:case Op::unseal:case Op::symbol:case Op::inverse_symbol:
 if(a>=256)return {Status::invalid,0};
 if(op==Op::seal||op==Op::unseal)v=N::DUTCH_FOLD::SEAL(static_cast<unsigned>(a),op==Op::unseal);
 else v=N::SYMBOL_PRIME::TRANSFORM(static_cast<unsigned>(a),op==Op::symbol?N::SYMBOL_PRIME::CHAOS:N::SYMBOL_PRIME::INVERSE(N::SYMBOL_PRIME::CHAOS));break;
 case Op::xorp:case Op::quaran:case Op::quaram:case Op::quaren:return {Status::hold,0};
 default:return {Status::invalid,0};
 }return {Status::ready,v};
}
inline constexpr Op cadence[4]{Op::flip,Op::flop,Op::flop,Op::flip};
struct Step {Op op;U operand;bool present;};
struct Program {Step cells[9][9];unsigned rows,cols;};
struct Trace {U initial,value;unsigned completed;Status status;};
constexpr Trace run(const Program& p,U initial,U m) noexcept {
 Trace t{initial,initial,0,Status::invalid};
 if(!p.rows||p.rows>9||!p.cols||p.cols>9||eval(Op::nop,initial,0,m).status!=Status::ready)return t;
 for(unsigned r=0;r<p.rows;++r)for(unsigned c=0;c<p.cols;++c){auto s=p.cells[r][c];auto v=eval(s.op,t.value,s.operand,m,s.present);if(v.status!=Status::ready){t.status=v.status;return t;}t.value=v.value;++t.completed;}t.status=Status::ready;return t;
}
constexpr Program default_program(U mask) noexcept {Program p{};p.rows=9;p.cols=9;for(unsigned r=0;r<9;++r)for(unsigned c=0;c<9;++c)p.cells[r][c]=c<8?Step{cadence[c%4],mask,true}:Step{Op::nop,0,false};return p;}
enum class Feature:unsigned { scalar,mmx,sse,sse2,sse3,ssse3,sse41,sse42,avx,avx2,avx512,fma,aes,bmi1,bmi2,neon,sve,sve2,rvv };
struct Capability {Feature feature;bool cpu,os,backend,exact_equivalence;};
constexpr bool native_allowed(Capability c) noexcept {return static_cast<unsigned>(c.feature)<=static_cast<unsigned>(Feature::rvv)&&c.cpu&&c.os&&c.backend&&c.exact_equivalence;}
constexpr bool fixtures() noexcept {
 const U masks[]{65535ULL,16777215ULL,4294967295ULL};
 for(U m:masks){auto t=run(default_program(m),69,m);if(t.status!=Status::ready||t.completed!=81||t.value!=69)return false;
 if(eval(Op::add,m,1,m).status!=Status::invalid||eval(Op::div_exact,3,2,m).status!=Status::invalid||eval(Op::quaran,0,0,m).status!=Status::hold||eval(Op::bit_or,1,0,m,false).status!=Status::hold)return false;
 auto p=default_program(m);p.rows=10;if(run(p,0,m).completed)return false;}
 return !native_allowed({Feature::sse2,true,true,false,true});
}
static_assert(fixtures());
// New 81-slot processor protocol, distinct from legacy VISTA-9X9-v1.
// FLIP/FLOP use the XOR-mask semantics of FLYORFLEE::FLYING.
// No hardware SIMD instructions are executed by this scalar reference.
}
