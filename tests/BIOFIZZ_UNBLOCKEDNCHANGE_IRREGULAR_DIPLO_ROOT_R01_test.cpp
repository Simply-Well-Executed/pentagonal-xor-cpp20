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
#include "../shared/BIOFIZZ/BIOFIZZ_UNBLOCKEDNCHANGE_IRREGULAR_DIPLO_ROOT_R01.hpp"
namespace {
using namespace SWE::BIOFIZZ::UNBLOCKEDNCHANGE_IRREGULAR_DIPLO_ROOT_R01;
constexpr U N=130ULL;
constexpr B octet(char c) noexcept{return static_cast<B>(c>='a'?static_cast<U>(c-'a')+10ULL:static_cast<U>(c-'0'));}
constexpr bool hex(const Digest& d,const char (&text)[65]) noexcept {
 for(U i=0ULL;i<32ULL;++i)if(d.byte[i]!=static_cast<B>((static_cast<U>(octet(text[2ULL*i]))<<4ULL)|static_cast<U>(octet(text[2ULL*i+1ULL]))))return false;
 return true;
}
constexpr Page page(U i) noexcept {
 Page p{};for(U j=0ULL;j<8ULL;++j)p.byte[j]=static_cast<B>((i>>(8ULL*j))&255ULL);
 for(U j=0ULL;j<4088ULL;++j)p.byte[8ULL+j]=static_cast<B>((31ULL*i+17ULL*j)%256ULL);
 return p;
}
constexpr Digest flip(Digest d) noexcept{d.byte[0]=static_cast<B>(static_cast<U>(d.byte[0])^1ULL);return d;}
struct Index {
 Node node[2ULL*N]{};U count{};U missing{~U{0}},wrong{~U{0}},corrupt{~U{0}};
 bool read(U r,Node& out)const noexcept {
  if(r>=count||r==missing)return false;
  out=node[r];if(r==wrong)++out.range.start;if(r==corrupt)out.digest=flip(out.digest);return true;
 }
 bool append(Node x) noexcept {if(count>=2ULL*N)return false;node[count++]=x;return true;}
};
// Recursive oracle from original leaf commitments, not locator or frontier.
Digest reference(const Digest (&leaves)[N],U s,U n) noexcept {
 if(n==1ULL)return leaves[s];
 U k=1ULL;while(k*2ULL<n)k*=2ULL;
 return diplo(reference(leaves,s,k),reference(leaves,s+k,n-k));
}
constexpr bool coordinates() noexcept {
 Address a{};if(locate({5ULL,1ULL},13ULL,a)!=Status::candidate_only||a!=Address{8ULL,512ULL})return false;
 Journey j{};Range child{};
 if(supine({5ULL,1ULL},13ULL,j)!=Status::candidate_only||j!=Journey{{4ULL,2ULL},1ULL}||
    alpine(j.parent,j.branch,13ULL,child)!=Status::candidate_only||child!=Range{5ULL,1ULL})return false;
 const auto old=j;
 if(supine({0ULL,8ULL},13ULL,j)!=Status::frontier||j!=old)return false;
 const Range bad[]={{0ULL,0ULL},{1ULL,2ULL},{0ULL,3ULL},{13ULL,1ULL},{0ULL,16ULL},{0ULL,1ULL<<63ULL}};
 const auto prior=a;
 for(auto x:bad)if(locate(x,13ULL,a)!=Status::reject_range||a!=prior||supine(x,13ULL,j)!=Status::reject_range||j!=old)return false;
 if(locate({0ULL,1ULL},MAX_PAGES+1ULL,a)!=Status::reject_range||a!=prior||
    locate({0ULL,1ULL},0ULL,a)!=Status::reject_range||a!=prior||
    alpine({0ULL,2ULL},2ULL,13ULL,child)!=Status::reject_range||child!=Range{5ULL,1ULL}||
    alpine({0ULL,1ULL},0ULL,13ULL,child)!=Status::reject_range||child!=Range{5ULL,1ULL})return false;
 if(locate({MAX_PAGES-1ULL,1ULL},MAX_PAGES,a)!=Status::candidate_only||a.offset>MAX_FILE-63ULL)return false;
 Frontier f{};if(decompose(13ULL,f)!=Status::candidate_only||f.count!=3ULL||
  f.member[0]!=Range{0ULL,8ULL}||f.member[1]!=Range{8ULL,4ULL}||f.member[2]!=Range{12ULL,1ULL})return false;
 const auto keep=f;if(decompose(MAX_PAGES+1ULL,f)!=Status::reject_range||f!=keep)return false;
 return decompose(MAX_PAGES,f)==Status::candidate_only&&f.count==51ULL;
}
static_assert(coordinates());
bool exercise() noexcept {
 const B abc[3]={97,98,99};
 if(!hex(empty_root(),"e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")||
    !hex(digest_message(abc),"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")||
    !hex(leaf(page(0ULL)),"258745763f8b83fb775dfc64f94f08e53bf138bba80c967f0ba40b6066d252a9"))return false;
 Index index{};Node frontier[51]{};U fc=0ULL;Digest leaves[N]{},roots[N+1ULL]{};
 roots[0]=empty_root();Digest empty{};
 if(root_from_index(index,0ULL,empty)!=Status::candidate_only||empty!=roots[0])return false;
 U ic=0ULL,cc=0ULL,ib=0ULL,cb=0ULL,leftWrong=0ULL,reverseWrong=0ULL,coords=0ULL;
 for(U n=1ULL;n<=N;++n){
  const auto p=page(n-1ULL);leaves[n-1ULL]=leaf(p);Node x{{n-1ULL,1ULL},leaves[n-1ULL]};
  if(!index.append(x))return false;
  while(fc&&frontier[fc-1ULL].range.width==x.range.width){
   const auto l=frontier[--fc];x={{l.range.start,l.range.width+x.range.width},diplo(l.digest,x.digest)};
   if(!index.append(x))return false;
  }
  frontier[fc++]=x;roots[n]=reference(leaves,0ULL,n);Digest actual{};
  if(root_from_index(index,n,actual)!=Status::candidate_only||actual!=roots[n])return false;
  Frontier f{};if(decompose(n,f)!=Status::candidate_only||f.count!=fc)return false;
  for(U j=0ULL;j<fc;++j){Address a{};Node stored{};
   if(f.member[j]!=frontier[j].range||locate(f.member[j],n,a)!=Status::candidate_only||
      !index.read(a.record,stored)||stored.range!=frontier[j].range||stored.digest!=frontier[j].digest)return false;
   ++coords;
  }
  if(fc>2ULL){Digest d=frontier[0].digest;for(U j=1ULL;j<fc;++j)d=diplo(d,frontier[j].digest);if(d==actual)return false;++leftWrong;}
  if(fc>1ULL){Digest d=frontier[0].digest;for(U j=1ULL;j<fc;++j)d=diplo(frontier[j].digest,d);if(d==actual)return false;++reverseWrong;}
  if(n==13ULL&&!hex(actual,"eafe378ee75a5c6b02cca499ef7ccd1489471d85b42289a0302df00eb12973bc"))return false;
  Proof none{};
  if(prove_consistency(index,n,n,none)!=Status::candidate_only||none.count||
     verify_consistency(n,n,actual,actual,none)!=Status::candidate_only||
     verify_consistency(n,n,actual,flip(actual),none)!=Status::reject_content||
     prove_consistency(index,0ULL,n,none)!=Status::candidate_only||none.count||
     verify_consistency(0ULL,n,roots[0],actual,none)!=Status::candidate_only)return false;
  for(U i=0ULL;i<n;++i){
   Proof q{};const auto original=page(i);
   if(prove_inclusion(index,n,i,q)!=Status::candidate_only||verify_inclusion(n,i,original,q,actual)!=Status::candidate_only)return false;
   ++ic;auto bad=q;
   if(verify_inclusion(n,i,original,q,flip(actual))!=Status::reject_content)return false;++ib;
   bad.sibling[bad.count++]=Digest{};
   if(verify_inclusion(n,i,original,bad,actual)!=Status::reject_content)return false;++ib;
   if(q.count){
    bad=q;--bad.count;if(verify_inclusion(n,i,original,bad,actual)!=Status::reject_content)return false;++ib;
    for(U j=0ULL;j<q.count;++j){bad=q;bad.sibling[j]=flip(bad.sibling[j]);
     if(verify_inclusion(n,i,original,bad,actual)!=Status::reject_content)return false;++ib;}
   }
  }
  for(U m=1ULL;m<n;++m){
   Proof q{};if(prove_consistency(index,m,n,q)!=Status::candidate_only||!q.count||
     verify_consistency(m,n,roots[m],actual,q)!=Status::candidate_only)return false;
   ++cc;
   if(verify_consistency(m,n,flip(roots[m]),actual,q)!=Status::reject_content||
      verify_consistency(m,n,roots[m],flip(actual),q)!=Status::reject_content)return false;
   cb+=2ULL;
   auto bad=q;bad.sibling[bad.count++]=Digest{};
   if(verify_consistency(m,n,roots[m],actual,bad)!=Status::reject_content)return false;++cb;
   bad=q;--bad.count;if(verify_consistency(m,n,roots[m],actual,bad)!=Status::reject_content)return false;++cb;
   for(U j=0ULL;j<q.count;++j){bad=q;bad.sibling[j]=flip(bad.sibling[j]);
    if(verify_consistency(m,n,roots[m],actual,bad)!=Status::reject_content)return false;++cb;}
  }
 }
 if(!hex(roots[N],"9b0f9dfd74217aeedd0e8873809f2831d84e6488e8b84465db594d7f383b7211")||
    index.count!=258ULL||ic!=8515ULL||cc!=8385ULL||ib!=81101ULL||cb!=88312ULL||coords!=453ULL||leftWrong!=99ULL||reverseWrong!=122ULL)return false;
 // Test a wrong/missing index node and a correctly shaped corrupted digest.
 Proof p{};if(prove_inclusion(index,13ULL,5ULL,p)!=Status::candidate_only||p.count!=4ULL)return false;
 const auto prior=p;
 index.missing=7ULL;
 if(prove_inclusion(index,13ULL,5ULL,p)!=Status::short_missing||!requires_grounding(Status::short_missing)||p!=prior)return false;
 index.missing=~U{0};index.wrong=7ULL;
 if(prove_inclusion(index,13ULL,5ULL,p)!=Status::reject_binding||p!=prior)return false;
 index.wrong=~U{0};index.corrupt=7ULL;
 if(prove_inclusion(index,13ULL,5ULL,p)!=Status::candidate_only||verify_inclusion(13ULL,5ULL,page(5ULL),p,roots[13])!=Status::reject_content)return false;
 index.corrupt=~U{0};
 if(prove_inclusion(index,13ULL,5ULL,p)!=Status::candidate_only||p!=prior||
    prove_inclusion(index,13ULL,13ULL,p)!=Status::reject_range||p!=prior||
    prove_consistency(index,14ULL,13ULL,p)!=Status::reject_range||p!=prior)return false;
 auto altered=page(5ULL);altered.byte[4095]=static_cast<B>(static_cast<U>(altered.byte[4095])^1ULL);
 return verify_inclusion(13ULL,5ULL,altered,p,roots[13])==Status::reject_content&&
  verify_inclusion(13ULL,4ULL,page(4ULL),p,roots[13])==Status::reject_content;
}
}
int main(){return coordinates()&&exercise()?0:1;}
