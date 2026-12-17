// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_PRINTEXAS.hpp"
namespace D=GLONASS::CONCERTO::DOCUMENTS;
int main(){
 D::ROW rows[1]={{1,2,3,4,nullptr,nullptr}};
 D::A::RANK ranks[1]{};D::A::REPORT report{};
 if(D::reconcile(rows,1,nullptr,ranks,report)!=D::STATUS::HOLD||report.rows)return 1;
 rows[0].source=0;
 if(D::reconcile(rows,1,nullptr,ranks,report)!=D::STATUS::REJECTED||report.rows)return 2;
 return D::RELEASE_HOLD&&!D::PRINT_PERMITTED&&!D::DURABLE?0:3;
}
