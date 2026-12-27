/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "ARRI_BLOCK_PUZZLE_R15.hpp"
// Recreational game answer-key accessibility, not a deduction engine.
namespace SWE::ARRI_BLOCK_PUZZLE_ASSIST_R16 {
namespace P=ARRI_BLOCK_PUZZLE_R15;
enum class Action:unsigned {ONE_SAFE_BLOCK,PLAY_FOR_ME};
struct Receipt {
 Action action{};P::Board before{},after{};
 unsigned newly_opened{},removed_flags{},added_flags{};
 P::Phase phase{};
};
constexpr const char* label(Action a) noexcept {
 switch(a){
 case Action::ONE_SAFE_BLOCK:return "Reveal one safe block";
 case Action::PLAY_FOR_ME:return "Play it for me";
 }
 return "Invalid action";
}
constexpr const char* status(P::Phase p) noexcept {
 switch(p){
 case P::Phase::PLAYING:return "Playing";
 case P::Phase::WON:return "Puzzle complete";
 case P::Phase::LOST:return "Game over";
 }
 return "Invalid phase";
}
// Explicit invocation only; no automatic start or timer. Uses the
// recreational game's built-in answer key with disclosed assistance.
constexpr P::Result invoke(P::Board& board,Action action,Receipt& out) noexcept {
 if(!P::valid(board)||(action!=Action::ONE_SAFE_BLOCK&&action!=Action::PLAY_FOR_ME))
  return P::Result::REJECTED;
 if(P::phase(board)!=P::Phase::PLAYING)return P::Result::HOLD;
 unsigned n{},mask{};
 if(!P::extent(board.shape,n,mask))return P::Result::HOLD;
 Receipt z{};z.action=action;z.before=board;z.after=board;
 const unsigned safe=mask&~board.mines;
 if(action==Action::PLAY_FOR_ME){
  z.after.opened=safe;
  z.after.flags=board.mines;
 }else{
  // Exactly one block, even if its clue is zero; no extra input required.
  const unsigned remaining=safe&~board.opened;
  unsigned i=0;
  while(i<n&&!(remaining&(1u<<i)))++i;
  if(i==n)return P::Result::HOLD;
  const unsigned bit=1u<<i;
  z.after.flags&=~bit;
  z.after.opened|=bit;
 }
 if(!P::valid(z.after)||(z.after.opened&board.mines)||
 (z.after.opened&board.opened)!=board.opened)return P::Result::HOLD;
 z.newly_opened=P::count(z.after.opened&~board.opened);
 z.removed_flags=P::count(board.flags&~z.after.flags);
 z.added_flags=P::count(z.after.flags&~board.flags);
 z.phase=P::phase(z.after);
 board=z.after;out=z;return P::Result::PASS;
}
inline constexpr bool ACCEPTED=false,RELEASE_HOLD=true;
}
