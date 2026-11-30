/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "STANDARD.hpp"
namespace SWE::continuity {
inline constexpr signed int ROUND_LIMIT=5;
enum class STATUS:signed int {PENDING,PASS,HOLD};
constexpr bool SAME(const char* a,const char* b) noexcept {
    if(!a||!b)return false;
    while(*a&&*a==*b){++a;++b;}
    return *a==*b;
}
constexpr bool PRESENT(const char* s) noexcept{return s&&*s;}
struct FILE final {
    const char* path;
    const char* blob;
    bool inspected;
    standards::EVIDENCE pennyworth;
};
template<signed int N> requires (N>0)
struct CONTINUITY final {
    signed int pr;
    const char* head;
    const char* inspected_head;
    const char* license_blob;
    const char* inventory_reference;
    signed int reported;
    const char* inventory[N];
    FILE files[N];
    constexpr STATUS QUALIFY()const noexcept {
        if(pr<=0||!PRESENT(head)||!SAME(head,inspected_head)||
           !PRESENT(license_blob)||!PRESENT(inventory_reference)||reported!=N)
            return STATUS::HOLD;
        for(signed int i=0;i<N;++i){
            if(!PRESENT(inventory[i]))return STATUS::HOLD;
            signed int matches=0;
            for(signed int j=0;j<N;++j){
                if(i!=j&&SAME(inventory[i],inventory[j]))return STATUS::HOLD;
                const auto& f=files[j];
                if(SAME(inventory[i],f.path)){
                    ++matches;
                    if(!PRESENT(f.blob)||!f.inspected||
                       !standards::QUALIFIED(f.pennyworth))return STATUS::HOLD;
                }
            }
            if(matches!=1)return STATUS::HOLD;
        }
        return STATUS::PASS;
    }
};
struct PR_RECEIPT final {
    signed int pr;
    const char* head;
    STATUS status;
};
template<signed int N> requires(N>0)
constexpr PR_RECEIPT RECEIPT(const CONTINUITY<N>& c)noexcept{return {c.pr,c.head,c.QUALIFY()};}
struct ROUND final {
    signed int number;
    signed int expected;
    signed int inventory[ROUND_LIMIT];
    PR_RECEIPT receipts[ROUND_LIMIT];
    constexpr STATUS QUALIFY()const noexcept {
        if(number<=0||expected<=0||expected>ROUND_LIMIT)return STATUS::HOLD;
        bool pending=false;
        for(signed int i=0;i<ROUND_LIMIT;++i){
            if(i>=expected){
                if(inventory[i]!=0||receipts[i].pr!=0)return STATUS::HOLD;
                continue;
            }
            if(inventory[i]<=0)return STATUS::HOLD;
            for(signed int j=0;j<i;++j)if(inventory[i]==inventory[j])return STATUS::HOLD;
            const auto& r=receipts[i];
            if(r.pr==0){pending=true;continue;}
            if(r.pr!=inventory[i]||!PRESENT(r.head))return STATUS::HOLD;
            if(r.status==STATUS::HOLD)return STATUS::HOLD;
            if(r.status==STATUS::PENDING)pending=true;
            else if(r.status!=STATUS::PASS)return STATUS::HOLD;
        }
        return pending?STATUS::PENDING:STATUS::PASS;
    }
};
}
