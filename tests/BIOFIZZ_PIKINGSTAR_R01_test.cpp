// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_PIKINGSTAR_R01.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace P=GLONASS::BIOFIZZ::PIKINGSTAR_R01;namespace A=P::A;namespace D=P::D;namespace T=D::T;
using S=T::Status;using O=T::Op;
constexpr bool fixtures(){
 P::Model m({7,8,9,4});D::Context c{7,8,9,D::Kind::SCALAR,D::Policy::AUTO};
 T::Ratio out{99,1};auto r=m.execute(c,O::ADD,{1,6},{1,15},out);
 if(r.decision!=S::PASS||r.admission!=A::Admission::RECORDED||!A::same(out,{7,30}))return false;
 ++c.ticket;c.policy=D::Policy::INDUCE_JIE;
 r=m.execute(c,O::ADD,{1,6},{1,15},out);
 if(r.decision!=S::PASS||!A::same(out,{7,30}))return false;
 ++c.ticket;c.policy=D::Policy::AUTO;
 r=m.execute(c,O::DIV,{1,1},{0,1},out);
 if(r.decision!=S::REJECTED||!A::same(out,{7,30}))return false;
 auto stale=c;stale.generation++;
 if(m.execute(stale,O::ADD,{1,1},{1,1},out).admission!=A::Admission::SCOPE_REJECTED||m.size()!=3)return false;
 ++c.ticket;r=m.execute(c,O::ADD,{T::limit,1},{1,1},out);
 if(r.decision!=S::HOLD||r.admission!=A::Admission::RECORDED||!A::same(out,{7,30}))return false;
 ++c.ticket;
 if(m.execute(c,O::ADD,{1,1},{1,1},out).admission!=A::Admission::CAPACITY_HOLD||m.size()!=4)return false;
 A::Summary s{};
 if(!m.audit(s)||s.attempted!=4||s.published!=2||s.held!=1||s.rejected!=1||
 s.dagger!=1||s.jie!=1||s.discrepancies||m.budget().available)return false;
 A::Entry e{};if(!m.read(0,e)||!A::audit_entry(e))return false;
 e.reference_value.n++;if(A::audit_entry(e))return false;
 if(!m.read(0,e))return false;e.candidate.n++;
 A::reconcile(e);if(e.published||e.decision!=S::HOLD||e.finding!=A::Finding::DISCREPANCY)return false;
 P::Model bad({7,8,~0ULL,2});
 return bad.execute(c,O::ADD,{1,1},{1,1},out).admission==A::Admission::SCOPE_REJECTED;
}
static_assert(fixtures());
int main(){return fixtures()?0:1;}
