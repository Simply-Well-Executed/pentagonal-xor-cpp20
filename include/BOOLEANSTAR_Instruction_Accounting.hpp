// SPDX-License-Identifier: 0BSD
#pragma once
// Accounting for externally decoded, canonical x64 instruction records.
// This is NOT an x86 decoder, trace collector, or proof of decoder completeness.
namespace BOOLEANSTAR::Instruction {
using U64=unsigned long long;
static_assert(sizeof(U64)==8);
enum class Kind:unsigned { boolean, rotate_shift, arithmetic, transfer,
    compare_test, branch, call, ret, stack, other, count };
constexpr unsigned kinds=static_cast<unsigned>(Kind::count);
constexpr bool eq(const char* a,const char* b) noexcept {
    if(!a||!b)return false;
    while(*a&&*a==*b){++a;++b;}return *a==*b;
}
template<unsigned N> constexpr bool one(const char* s,const char* const(&a)[N]) noexcept {
    for(auto p:a)if(eq(s,p))return true;return false;
}
// Deliberately bounded vocabulary; canonical lowercase mnemonics only.
// Unknown mnemonics are not silently counted as OTHER.
struct Classification {Kind kind{Kind::other};bool recognized{};};
constexpr Classification classify(const char* s) noexcept {
    constexpr const char* logic[]{"and","or","xor","not","andn","vpand","vpor","vpxor"};
    constexpr const char* shift[]{"rol","ror","rcl","rcr","shl","sal","shr","sar","shld","shrd","rorx","shlx","shrx","sarx"};
    constexpr const char* arith[]{"add","adc","sub","sbb","inc","dec","neg","imul","mul","div","idiv","adcx","adox"};
    constexpr const char* move[]{"mov","movzx","movsx","movsxd","lea","xchg","bswap","movd","movq","movdqa","movdqu","vmovdqa","vmovdqu","cmove","cmovne","seta","setb","sete","setne"};
    constexpr const char* test[]{"cmp","test","bt"};
    constexpr const char* jump[]{"jmp","ja","jae","jb","jbe","jc","je","jg","jge","jl","jle","jna","jnae","jnb","jnbe","jnc","jne","jng","jnge","jnl","jnle","jno","jnp","jns","jnz","jo","jp","jpe","jpo","js","jz","jrcxz","jecxz","loop","loope","loopne"};
    constexpr const char* stack[]{"push","pop","pushfq","popfq","enter","leave"};
    constexpr const char* other[]{"nop","int3","endbr64","vzeroupper","pause","lfence","mfence","sfence","ud2"};
    if(one(s,logic))return {Kind::boolean,true};
    if(one(s,shift))return {Kind::rotate_shift,true};
    if(one(s,arith))return {Kind::arithmetic,true};
    if(one(s,move))return {Kind::transfer,true};
    if(one(s,test))return {Kind::compare_test,true};
    if(one(s,jump))return {Kind::branch,true};
    if(eq(s,"call"))return {Kind::call,true};
    if(eq(s,"ret")||eq(s,"retn"))return {Kind::ret,true};
    if(one(s,stack))return {Kind::stack,true};
    if(one(s,other))return {Kind::other,true};
    return {};
}
struct Site {U64 rva{};unsigned length{};const char* mnemonic{};};
struct Hit {U64 rva{},executions{};};
struct Totals {
    U64 sites{},bytes{},executions{};
    U64 static_kind[kinds]{},dynamic_kind[kinds]{};
    bool static_complete{},dynamic_complete{};
};
enum class Status:unsigned {invalid, unknown_mnemonic, overlapping, overflow,
    trace_mismatch, static_only, counted};
constexpr bool add(U64& a,U64 b) noexcept {if(b>~U64(0)-a)return false;a+=b;return true;}
// Sites must be ordered by RVA, nonoverlapping, inside [begin,end).
// Gaps are allowed (e.g. data); caller must supply independent coverage evidence.
// Hits must contain exactly one row per site in identical order, including zero.
// Trace completeness is an externally established precondition, not inferred.
constexpr Status account(const Site* sites,U64 n,U64 begin,U64 end,
    bool decoded_coverage,const Hit* hits,U64 m,bool trace_complete,Totals& out) noexcept {
    if(!sites||!n||begin>=end||!decoded_coverage||(!hits&&m)||
        (trace_complete&&(!hits||m!=n))||(!trace_complete&&(hits||m)))return Status::invalid;
    Totals t{};U64 previous=begin;
    for(U64 i=0;i<n;++i){
        const auto& s=sites[i];
        if(!s.length||s.length>15||s.rva<begin||s.rva>=end||s.length>end-s.rva)return Status::invalid;
        if(s.rva<previous)return Status::overlapping;
        previous=s.rva+s.length;
        const auto c=classify(s.mnemonic);
        if(!c.recognized)return Status::unknown_mnemonic;
        const unsigned k=static_cast<unsigned>(c.kind);
        if(!add(t.sites,1)||!add(t.bytes,s.length)||!add(t.static_kind[k],1))return Status::overflow;
        if(trace_complete){
            if(hits[i].rva!=s.rva)return Status::trace_mismatch;
            if(!add(t.executions,hits[i].executions)||!add(t.dynamic_kind[k],hits[i].executions))return Status::overflow;
        }
    }
    t.static_complete=true;t.dynamic_complete=trace_complete;out=t;
    return trace_complete?Status::counted:Status::static_only;
}
}
