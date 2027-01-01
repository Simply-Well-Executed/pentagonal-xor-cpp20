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
#include "../shared/BIOFIZZ/BIOFIZZ_BM02_01_RECURRENCE_R01.hpp"
namespace {
namespace D=SWE::BIOFIZZ::BM02_01_RECURRENCE_R01;
using W=D::W;using R=D::Relation;using S=D::Status;using X=D::Witness;
// Literal author reference from alternate exact-power derivation.
constexpr X expected[]={
 {1LL,-2LL,1LL,R::below},
 {2LL,8LL,2LL,R::below},
 {3LL,-26LL,6LL,R::equal},
 {4LL,80LL,24LL,R::below},
 {5LL,-242LL,120LL,R::below},
 {6LL,728LL,720LL,R::below},
 {7LL,-2186LL,5040LL,R::below},
 {8LL,6560LL,40320LL,R::below},
 {9LL,-19682LL,362880LL,R::below},
 {10LL,59048LL,3628800LL,R::below},
 {11LL,-177146LL,39916800LL,R::below},
 {12LL,531440LL,479001600LL,R::below},
 {13LL,-1594322LL,6227020800LL,R::below},
 {14LL,4782968LL,87178291200LL,R::below},
 {15LL,-14348906LL,1307674368000LL,R::below},
 {16LL,43046720LL,20922789888000LL,R::below},
 {17LL,-129140162LL,355687428096000LL,R::below},
 {18LL,387420488LL,6402373705728000LL,R::below},
 {19LL,-1162261466LL,121645100408832000LL,R::below},
 {20LL,3486784400LL,2432902008176640000LL,R::below}
};
constexpr X sentinel={-9LL,-10LL,-11LL,R::unknown};
constexpr bool same(const X& a,const X& b) noexcept {
 return a.n==b.n&&a.numerator==b.numerator&&a.denominator==b.denominator&&a.relation==b.relation;
}
constexpr bool case_for(W n) noexcept {
 X out=sentinel;
 const S status=D::evaluate(n,out);
 if(n<1LL||n>20LL)return status==S::outside_domain&&same(out,sentinel)&&!D::verify(n,out);
 if(status!=S::candidate_only||!same(out,expected[n-1LL])||!D::verify(n,out))return false;
 X m=out;m.n+=1LL;if(D::verify(n,m))return false;
 m=out;m.numerator+=1LL;if(D::verify(n,m))return false;
 m=out;m.denominator-=1LL;if(D::verify(n,m))return false;
 m=out;m.relation=out.relation==R::equal?R::below:R::equal;if(D::verify(n,m))return false;
 m=out;m.numerator=D::MIN_W;if(D::verify(n,m))return false;
 m=out;m.numerator=D::MAX_W;if(D::verify(n,m))return false;
 m=out;m.denominator=D::MAX_W;if(D::verify(n,m))return false;
 m=out;m.denominator=0LL;if(D::verify(n,m))return false;
 m=out;m.relation=R::unknown;if(D::verify(n,m))return false;
 return true;
}
constexpr bool suite() noexcept {
 for(W n=1LL;n<=20LL;++n)if(!case_for(n))return false;
 constexpr W invalid[]={D::MIN_W,-1LL,0LL,21LL,22LL,D::MAX_W};
 for(W n:invalid)if(!case_for(n))return false;
 return D::bound(D::MIN_W,1LL)==R::unknown&&D::bound(D::MAX_W,1LL)==R::unknown&&
  D::bound(1LL,0LL)==R::unknown&&D::bound(13LL,3LL)==R::equal&&
  D::bound(14LL,3LL)==R::unknown&&D::bound(12LL,3LL)==R::below&&
  D::RELEASE_HOLD&&!D::NATIVE_QUALIFIED&&!D::INDEPENDENT_PENCE;
}
static_assert(suite());
bool read_index(const char* s,W& out) noexcept {
 if(!s||s[0]<'0'||s[0]>'9')return false;
 if(s[1]<'0'||s[1]>'9')return false;
 if(s[2]!=0)return false;
 out=(static_cast<W>(s[0])-static_cast<W>('0'))*10LL+
     static_cast<W>(s[1])-static_cast<W>('0');
 return true;
}
}
int main(int argc,char** argv){
 if(argc==1)return suite()?0:1;
 if(argc!=2||!argv)return 10;
 W n=0LL;
 if(!read_index(argv[1],n))return 11;
 return case_for(n)?0:1;
}
