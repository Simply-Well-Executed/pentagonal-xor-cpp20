// SPDX-License-Identifier: 0BSD
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#include "../shared/BLOCKCHANGE_THAIZARKEEPERS_OBSERVE.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::PERSISTENCE {
STATUS observe_native(const wchar_t* directory,const REQUEST& request,
 BATCH_SCAN& fresh,OBSERVATION& out) noexcept {
 if(reconcile(request,nullptr)==STATUS::CONTRADICTED)return STATUS::CONTRADICTED;
 if(!directory||!*directory||fresh.seen||fresh.key_count||fresh.reserved.count||
 fresh.verified||fresh.prefix||fresh.conflict||fresh.uncertain)return STATUS::HOLD;
 const auto state=NATIVE::inspect_batch(directory,fresh);
 OBSERVATION candidate{};
 candidate.receipt={request,fresh.verified,fresh.prefix,fresh.reserved.count,state};
 // Only a consistent inspector result proves namespace completeness for
 // this conservative adapter; incomplete scans remain diagnostic.
 const bool complete=state==SCAN::CONSISTENT;
 const bool accounted=ACCOUNTING::derive(fresh,complete,candidate.ledger);
 candidate.qualification=reconcile(request,&candidate.receipt);
 if(!accounted||fresh.seen>request.expected)
  candidate.qualification=STATUS::CONTRADICTED;
 out=candidate;return out.qualification;
}
}
