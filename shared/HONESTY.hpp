/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
namespace SWE::HONESTY {
enum class STATUS {HOLD,PASS,FAIL};
struct OBSERVATION {
 const char* scope;
 const char* source_revision;
 const char* inspected_revision;
 const char* evidence;
 unsigned expected,inspected,passed,failed;
};
constexpr bool PRESENT(const char* s){return s&&*s;}
constexpr bool SAME(const char* a,const char* b){
 if(!PRESENT(a)||!PRESENT(b))return false;
 while(*a&&*a==*b){++a;++b;}return *a==*b;
}
constexpr STATUS REPORT(const OBSERVATION& o){
 if(!PRESENT(o.scope)||!PRESENT(o.evidence)||
 !SAME(o.source_revision,o.inspected_revision)||!o.expected||
 o.inspected>o.expected||o.passed>o.inspected||
 o.failed>o.inspected-o.passed)return STATUS::HOLD;
 if(o.failed)return STATUS::FAIL;
 if(o.inspected!=o.expected||o.passed!=o.inspected)return STATUS::HOLD;
 return STATUS::PASS;
}
struct HONESTY {
 OBSERVATION observation;
 STATUS claimed;
};
constexpr bool VERIFY(const HONESTY& h){
 return REPORT(h.observation)==h.claimed;
}
}
