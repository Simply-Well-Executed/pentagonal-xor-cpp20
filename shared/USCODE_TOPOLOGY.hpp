// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::USCODE {
using U=unsigned long long;
enum class KIND { CONTAINS, REFERENCES, DEFINES, EXCEPTION, AMENDS };
enum class STATUS { EXACT, HOLD, REJECTED };
struct NODE { U id,edition,source; };
struct EDGE { U from,to,source; KIND kind; };
struct COVERAGE { U reached, traversed; bool complete; };
// Dense indices are snapshot-local, not statutory identifiers. Source IDs
// refer to external immutable manifests. Direction is explicit.
template<unsigned N,unsigned E> constexpr STATUS traverse(
 const NODE (&nodes)[N],const EDGE (&edges)[E],unsigned root,
 bool (&seen)[N],COVERAGE& out) noexcept {
 static_assert(N>0&&N<=4096&&E<=65536);
 if(root>=N)return STATUS::REJECTED;
 for(unsigned i=0;i<N;++i){
  if(!nodes[i].id||!nodes[i].edition||!nodes[i].source||
     nodes[i].edition!=nodes[root].edition)return STATUS::REJECTED;
  for(unsigned j=0;j<i;++j)if(nodes[i].id==nodes[j].id)return STATUS::REJECTED;
 }
 for(const auto&e:edges)if(e.from>=N||e.to>=N||!e.source||
  static_cast<unsigned>(e.kind)>static_cast<unsigned>(KIND::AMENDS))return STATUS::REJECTED;
 bool visited[N]{};unsigned queue[N]{};unsigned head=0,tail=1;queue[0]=root;visited[root]=true;
 U traversed=0;
 while(head<tail){
  unsigned v=queue[head++];
  for(const auto&e:edges)if(e.from==v){
   ++traversed;
   if(!visited[e.to]){visited[e.to]=true;queue[tail++]=static_cast<unsigned>(e.to);}
  }
 }
 for(unsigned i=0;i<N;++i)seen[i]=visited[i];
 out={tail,traversed,tail==N};return STATUS::EXACT;
}
constexpr bool regression() noexcept {
 const NODE n[]={{1,1,1},{2,1,2},{3,1,3},{4,1,4}};
 const EDGE e[]={{0,1,1,KIND::CONTAINS},{1,2,2,KIND::REFERENCES},{2,0,3,KIND::REFERENCES}};
 bool seen[4]{};COVERAGE c{};
 return traverse(n,e,0,seen,c)==STATUS::EXACT&&c.reached==3&&c.traversed==3&&
 !c.complete&&seen[0]&&seen[1]&&seen[2]&&!seen[3];
}
static_assert(regression());
inline constexpr bool CORPUS_INGESTED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
