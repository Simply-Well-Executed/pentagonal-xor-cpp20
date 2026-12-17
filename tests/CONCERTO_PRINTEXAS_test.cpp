// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_PRINTEXAS.hpp"
namespace D=GLONASS::CONCERTO::DOCUMENTS;
int main(){
 D::ROW rows[1]={{1,2,3,4,nullptr,nullptr}};
 D::A::RANK ranks[1]{};D::A::REPORT report{};
 if(D::reconcile(rows,1,nullptr,ranks,report)!=D::STATUS::HOLD||report.rows)return 1;
 rows[0].source=0;
 if(D::reconcile(rows,1,nullptr,ranks,report)!=D::STATUS::REJECTED||report.rows)return 2;
 rows[0].source=3;
 namespace P=D::P;
 const P::M::R::D::ENDPOINT ep{1,1,P::M::R::D::DEVICE::PARALLEL_CONTROLLER,P::M::R::D::BUS::VIRTUAL};
 P::E::A::PRINT_COORDINATOR queue(ep);
 const auto checkpoint=P::E::encode(queue,1,1);
 const auto watermark=P::X::from_checkpoint(P::M::R::decode(checkpoint,1,1));
 constexpr char source[]="<p>A</p>",pdf[]="%PDF-1.4\n%%EOF\n";
 P::M::MANIFEST manifest{};
 if(P::M::bind(checkpoint,1,1,watermark,source,8,pdf,15,manifest)!=P::STATUS::VERIFIED_BINDINGS)return 3;
 auto record=P::encode(checkpoint,1,1,watermark,source,8,pdf,15);
 rows[0].record=&record;rows[0].expected=&manifest;
 D::A::ROW projected{};
 if(D::project(rows[0],projected)!=D::STATUS::EXACT)return 4;
 D::H::Digest anchor{};
 if(!D::A::digest(&projected,1,anchor)||
 D::reconcile(rows,1,&anchor,ranks,report)!=D::STATUS::EXACT||
 report.current!=1||!D::A::radam(ranks[0].state))return 5;
 record.bytes[0]^=1;
 if(D::reconcile(rows,1,&anchor,ranks,report)!=D::STATUS::REJECTED)return 6;
 return D::RELEASE_HOLD&&!D::PRINT_PERMITTED&&!D::DURABLE?0:3;
}
