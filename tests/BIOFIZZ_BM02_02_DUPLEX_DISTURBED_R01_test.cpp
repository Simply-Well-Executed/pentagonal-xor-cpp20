/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_BM02_02_DUPLEX_DISTURBED_R01.hpp"
namespace {
namespace D=SWE::BIOFIZZ::BM02_02_DUPLEX_DISTURBED_R01;namespace R=D::R;
using W=D::W;using U=D::U;using S=D::Status;using C=D::C;
struct Masks {U failed,interaction,hidden;};
constexpr Masks expected[]={
{0x11ccc000123ULL,0x0ULL,0x0ULL},
{0x11aaa001043ULL,0x0ULL,0x0ULL},
{0x11666010087ULL,0x0ULL,0x0ULL},
{0x13ee0000123ULL,0x0ULL,0x0ULL},
{0x11eec000001ULL,0x2000002ULL,0x0ULL},
{0x11eea002407ULL,0x4000000ULL,0x0ULL},
{0x11ee6020803ULL,0x8000000ULL,0x0ULL},
{0x15e0e001043ULL,0x0ULL,0x0ULL},
{0x11ece002403ULL,0x20000000ULL,0x0ULL},
{0x11eae000003ULL,0x40000003ULL,0x0ULL},
{0x11e6e048003ULL,0x80000000ULL,0x0ULL},
{0x190ee010083ULL,0x0ULL,0x0ULL},
{0x11cee020803ULL,0x200000000ULL,0x0ULL},
{0x11aee048003ULL,0x400000000ULL,0x0ULL},
{0x116ee000003ULL,0x800000003ULL,0x0ULL},
{0x666001160ULL,0x0ULL,0x0ULL},
{0xaaa0101a4ULL,0x0ULL,0x0ULL},
{0x222c000000ULL,0x2000000ULL,0x0ULL},
{0x10220000123ULL,0x0ULL,0x0ULL},
{0x226002524ULL,0x0ULL,0x0ULL},
{0x22a020920ULL,0x0ULL,0x0ULL},
{0x42c2001160ULL,0x20000000ULL,0x0ULL},
{0x202002520ULL,0x0ULL,0x0ULL},
{0x10262000123ULL,0x0ULL,0x0ULL},
{0x2a2048120ULL,0x0ULL,0x0ULL},
{0x8c220101a0ULL,0x200000000ULL,0x0ULL},
{0x22020920ULL,0x0ULL,0x0ULL},
{0x622048120ULL,0x0ULL,0x0ULL},
{0x10a22000123ULL,0x0ULL,0x0ULL},
{0xccc0110c4ULL,0x0ULL,0x0ULL},
{0x244a001160ULL,0x4000000ULL,0x0ULL},
{0x10446001043ULL,0x0ULL,0x0ULL},
{0x440003444ULL,0x0ULL,0x0ULL},
{0x44c021840ULL,0x0ULL,0x0ULL},
{0x44a4000003ULL,0x40000003ULL,0x0ULL},
{0x464003440ULL,0x0ULL,0x0ULL},
{0x10404001043ULL,0x0ULL,0x0ULL},
{0x4c4049040ULL,0x0ULL,0x0ULL},
{0x8a440110c0ULL,0x400000000ULL,0x0ULL},
{0x644021841ULL,0x1ULL,0x0ULL},
{0x44049040ULL,0x0ULL,0x0ULL},
{0x10c44001043ULL,0x0ULL,0x0ULL},
{0x28860101a4ULL,0x8000000ULL,0x0ULL},
{0x1088a010087ULL,0x0ULL,0x0ULL},
{0x88c012480ULL,0x0ULL,0x0ULL},
{0x880030884ULL,0x0ULL,0x0ULL},
{0x48680110c4ULL,0x80000000ULL,0x0ULL},
{0x8a8012484ULL,0x0ULL,0x0ULL},
{0x108c8010087ULL,0x0ULL,0x0ULL},
{0x808058084ULL,0x0ULL,0x0ULL},
{0x8688000004ULL,0x800000000ULL,0x0ULL},
{0xa88030884ULL,0x0ULL,0x0ULL},
{0xc88058084ULL,0x0ULL,0x0ULL},
{0x10088010087ULL,0x0ULL,0x0ULL},
{0x1200c000123ULL,0x0ULL,0x0ULL},
{0x200a002524ULL,0x0ULL,0x0ULL},
{0x2006020920ULL,0x0ULL,0x0ULL},
{0x60ee001160ULL,0x0ULL,0x0ULL},
{0x202e002520ULL,0x0ULL,0x0ULL},
{0x1204e000123ULL,0x0ULL,0x0ULL},
{0x208e048120ULL,0x0ULL,0x0ULL},
{0xae0e0101a0ULL,0x0ULL,0x0ULL},
{0x220e020920ULL,0x0ULL,0x0ULL},
{0x240e048120ULL,0x0ULL,0x0ULL},
{0x1280e000123ULL,0x0ULL,0x0ULL},
{0x10006002407ULL,0x0ULL,0x0ULL},
{0x1000a020803ULL,0x0ULL,0x0ULL},
{0x140e2001043ULL,0x0ULL,0x0ULL},
{0x10022002403ULL,0x0ULL,0x0ULL},
{0x10042000003ULL,0x3ULL,0x0ULL},
{0x10082048003ULL,0x0ULL,0x0ULL},
{0x18e02010083ULL,0x0ULL,0x0ULL},
{0x10202020803ULL,0x0ULL,0x0ULL},
{0x10402048003ULL,0x0ULL,0x0ULL},
{0x10802000003ULL,0x3ULL,0x0ULL},
{0xc022c04ULL,0x0ULL,0x0ULL},
{0x40e4003444ULL,0x0ULL,0x0ULL},
{0x24000004ULL,0x0ULL,0x0ULL},
{0x10044002407ULL,0x0ULL,0x0ULL},
{0x8404a404ULL,0x0ULL,0x0ULL},
{0x8e04012484ULL,0x0ULL,0x0ULL},
{0x204022c04ULL,0x0ULL,0x0ULL},
{0x40404a404ULL,0x0ULL,0x0ULL},
{0x10804002407ULL,0x0ULL,0x0ULL},
{0x40e8021841ULL,0x1ULL,0x0ULL},
{0x28022c00ULL,0x0ULL,0x0ULL},
{0x10048020803ULL,0x0ULL,0x0ULL},
{0x88068800ULL,0x0ULL,0x0ULL},
{0x8e08030880ULL,0x0ULL,0x0ULL},
{0x208000003ULL,0x3ULL,0x0ULL},
{0x408068800ULL,0x0ULL,0x0ULL},
{0x10808020803ULL,0x0ULL,0x0ULL},
{0x40c0003440ULL,0x0ULL,0x0ULL},
{0x140a0001043ULL,0x0ULL,0x0ULL},
{0x4060049040ULL,0x0ULL,0x0ULL},
{0xcee00110c0ULL,0x0ULL,0x0ULL},
{0x42e0021840ULL,0x0ULL,0x0ULL},
{0x44e0049040ULL,0x0ULL,0x0ULL},
{0x148e0001043ULL,0x0ULL,0x0ULL},
{0x10060002403ULL,0x0ULL,0x0ULL},
{0xa004a400ULL,0x0ULL,0x0ULL},
{0x8e20012480ULL,0x0ULL,0x0ULL},
{0x220022c00ULL,0x0ULL,0x0ULL},
{0x42004a400ULL,0x0ULL,0x0ULL},
{0x10820002403ULL,0x0ULL,0x0ULL},
{0x100c0048003ULL,0x0ULL,0x0ULL},
{0x18e40010083ULL,0x0ULL,0x0ULL},
{0x10240020803ULL,0x0ULL,0x0ULL},
{0x10440048003ULL,0x0ULL,0x0ULL},
{0x10840000001ULL,0x2ULL,0x0ULL},
{0x8e80058080ULL,0x0ULL,0x0ULL},
{0x280068800ULL,0x0ULL,0x0ULL},
{0x480000000ULL,0x0ULL,0x0ULL},
{0x10880048003ULL,0x0ULL,0x0ULL},
{0x8c00030880ULL,0x0ULL,0x0ULL},
{0x8a00058080ULL,0x0ULL,0x0ULL},
{0x18600010083ULL,0x0ULL,0x0ULL},
{0x600068800ULL,0x0ULL,0x0ULL},
{0x10a00020803ULL,0x0ULL,0x0ULL},
{0x10c00048003ULL,0x0ULL,0x0ULL}
};
constexpr R::Input source={4LL,{{{1LL,0LL},{}},{{1LL,0LL},{}},{{1LL,0LL},{}},{{-1LL,0LL},{}}}};
void flip(R::Witness& w,W k) noexcept {auto& a=w.joint[k/4LL][k%4LL].re.a;a=-a;}
bool suite() noexcept {
 R::Witness base{};if(R::evaluate(source,base)!=R::Status::candidate_only)return false;
 const R::Witness saved=base;W n=0LL;
 for(W a=0LL;a<16LL;++a)for(W b=a+1LL;b<16LL;++b){
  R::Witness x=base;flip(x,a);flip(x,b);const R::Witness original=x;
  const auto ab=D::duplex(source,base,x,a,b),ba=D::duplex(source,base,x,b,a);
  const auto& want=expected[n++];
  if(ab.status!=(want.failed?S::disturbed_candidate:S::no_disturbance)||ba.status!=ab.status||
   ab.failed!=want.failed||ab.nonzero_interaction!=want.interaction||ab.hidden_interaction!=want.hidden||
   ba.failed!=ab.failed||ba.nonzero_interaction!=ab.nonzero_interaction||ba.hidden_interaction!=ab.hidden_interaction||
   !R::same(base,saved)||!R::same(x,original))return false;
  if(want.failed&&(!R::same(ab.disturbed,x)||!R::same(ba.disturbed,x)))return false;
  for(W e=0LL;e<41LL;++e){
   const auto& f=ab.eq[e];const auto& g=ba.eq[e];
   if(!R::same(f.clean,g.clean)||!R::same(f.a,g.b)||!R::same(f.b,g.a)||
    !R::same(f.both,g.both)||!R::same(f.interaction,g.interaction))return false;
  }
 }
 R::Witness x=base;flip(x,2LL);flip(x,8LL);const auto q=D::duplex(source,base,x,2LL,8LL);
 if(q.status!=S::disturbed_candidate||!R::same(q.eq[0].both,C{{-4LL,0LL},{}})||
    !R::same(q.eq[0].interaction,C{{-4LL,0LL},{}}))return false;
 if(D::duplex(source,base,x,2LL,2LL).status!=S::pair_rejected||
    D::duplex(source,base,x,2LL,9LL).status!=S::pair_rejected)return false;
 x.xx.a+=1LL;if(D::duplex(source,base,x,2LL,8LL).status!=S::pair_rejected)return false;
 // Imaginary sign interventions: exact Hermitian residuals, not real-only.
 constexpr R::Input imag={2LL,{{{1LL,0LL},{}},{},{},{{},{1LL,0LL}}}};
 R::Witness ib{};if(R::evaluate(imag,ib)!=R::Status::candidate_only)return false;
 R::Witness io=ib;io.joint[0][3].im.a=1LL;io.joint[3][0].im.a=-1LL;
 const auto ir=D::duplex(imag,ib,io,3LL,12LL);
 return n==120LL&&ir.status==S::disturbed_candidate&&R::same(ir.disturbed,io)&&
  R::same(ir.eq[3].both,C{{-4LL,0LL},{}});
}
}
int main(){return suite()&&D::RELEASE_HOLD&&!D::NATIVE_QUALIFIED&&!D::INDEPENDENT_PENCE?0:1;}
