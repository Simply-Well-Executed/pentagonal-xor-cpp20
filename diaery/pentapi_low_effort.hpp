/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#ifndef SWE_DIAERY_PENTAPI_LOW_EFFORT_HPP
#define SWE_DIAERY_PENTAPI_LOW_EFFORT_HPP
#include "pentapi.hpp"

namespace swe::diaery::pentapi::low_effort {
struct TARGET {
    unsigned root, branch, page, action;
};

constexpr bool valid(TARGET t) noexcept {
    const seals::Selection s{t.root,t.branch,t.page,true};
    return seals::valid(s) && seals::visible(s,t.action);
}

// Resolve location only; never invoke an action.
constexpr State locate(State s,TARGET t) noexcept {
    if(!valid(t))return s;
    s=pentapi::root(s,t.root);
    s=pentapi::branch(s,t.branch);
    return pentapi::page(s,t.page);
}

// Caller must establish explicit authorization, actual invocation, current
// menu generation and observed outcome before recording. Not a durable ledger.
constexpr State record(State s,TARGET t,bool invoked,bool succeeded) noexcept {
    if(!invoked||!valid(t)||!pentapi::terminal_visible(s,t.action))return s;
    if(s.selection.root!=t.root||s.selection.branch!=t.branch||
       s.selection.page!=t.page)return s;
    return pentapi::complete(s,t.action,succeeded);
}

constexpr bool same(State a,State b) noexcept {
    return a.selection.root==b.selection.root &&
        a.selection.branch==b.selection.branch &&
        a.selection.page==b.selection.page &&
        a.selection.expanded==b.selection.expanded &&
        a.phase==b.phase && a.last_action==b.last_action &&
        a.completed==b.completed && a.has_completed==b.has_completed &&
        a.last_action_succeeded==b.last_action_succeeded;
}

constexpr bool verify() noexcept {
    const auto start=pentapi::initial();
    const TARGET invalid{seals::ROOTS,0u,0u,0u};
    if(!same(locate(start,invalid),start))return false;
    for(unsigned action=0;action<access::COUNT;++action){
        const unsigned p=action/seals::TERMINALS;
        const TARGET t{p/(seals::BRANCHES*seals::PAGES),
            (p/seals::PAGES)%seals::BRANCHES,p%seals::PAGES,action};
        if(!valid(t))return false;
        auto standard=pentapi::page(pentapi::branch(
            pentapi::root(start,t.root),t.branch),t.page);
        auto direct=locate(start,t);
        if(!same(standard,direct)||!pentapi::invariant(direct)||
           direct.completed||direct.has_completed)return false;
        if(!same(record(direct,t,false,true),direct)||
           !same(record(start,t,true,true),start))return false;
        for(unsigned other=0;other<access::COUNT;++other){
            if(pentapi::terminal_visible(direct,other))continue;
            const unsigned q=other/seals::TERMINALS;
            const TARGET hidden{q/(seals::BRANCHES*seals::PAGES),
                (q/seals::PAGES)%seals::BRANCHES,q%seals::PAGES,other};
            if(!same(record(direct,hidden,true,true),direct))return false;
        }
        auto done=record(direct,t,true,true);
        if(done.phase!=Phase::Root||done.completed!=1u||
           !done.has_completed||!done.last_action_succeeded||
           done.last_action!=action)return false;
        if(!same(record(done,t,true,true),done))return false;
        auto failed=record(locate(done,t),t,true,false);
        if(failed.phase!=Phase::Root||failed.completed!=2u||
           !failed.has_completed||failed.last_action_succeeded||
           failed.last_action!=action||!same(pentapi::reset(failed),failed))
            return false;
    }
    return true;
}
static_assert(verify());
}
#endif
