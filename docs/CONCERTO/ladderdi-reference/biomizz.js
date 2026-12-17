// SPDX-License-Identifier: 0BSD
// NONADI BIOMIZZ C7 source-only candidate, no imports or npm dependencies.
// BigInt is required; exact Node version and native parity are unqualified.
"use strict";
const LIMIT = (1n << 64n) - 1n;
const RELEASE_HOLD = true;
function uint(x) { return typeof x === "bigint" && x >= 0n && x <= LIMIT; }
function pair(n,d) {
    let a=n,b=d;
    while (b !== 0n) { const r=a%b; a=b; b=r; }
    return [n/a,d/a];
}
function fold(xs,product) {
    if (!Array.isArray(xs) || xs.length>4096) return ["REJECTED",null];
    if (xs.length===0) return ["HOLD",null];
    let v=product?1n:0n;
    for (let i=0;i<xs.length;++i) {
        const x=xs[i];
        if (!uint(x)) return ["REJECTED",null];
        v=product?v*x:v+x;
        if (v>LIMIT) return ["HOLD",null];
    }
    return ["EXACT",v];
}
function sigma(xs) { return fold(xs,false); }
function pi(xs) { return fold(xs,true); }
function mean(xs) {
    const [s,v]=sigma(xs);
    return s==="EXACT"?[s,pair(v,BigInt(xs.length))]:[s,null];
}
function experience(a,e) {
    if (!uint(a)||!uint(e)) return ["REJECTED",null];
    return e===0n?["HOLD",null]:["EXACT",pair(a,e)];
}
function pigma(e,o) {
    if (!uint(e)||!uint(o)) return ["REJECTED",null];
    return [e===o?"EXACT":"REVIEW",e-o];
}
function precision(loss) {
    return uint(loss)&&loss<=100n?["EXACT",100n-loss]:["REJECTED",null];
}
function pAdmit(n,d) {
    return uint(n)&&uint(d)&&d>0n&&n<=d?"EXACT":"REJECTED";
}
function fixture() {
    const x=[1n,2n,3n];
    const s=sigma(x),p=pi(x),m=mean(x),e=experience(1n,2n),r=pigma(1n,2n),l=precision(50n);
    return s[0]==="EXACT"&&s[1]===6n&&p[0]==="EXACT"&&p[1]===6n&&
      m[0]==="EXACT"&&m[1][0]===2n&&m[1][1]===1n&&
      e[0]==="EXACT"&&e[1][0]===1n&&e[1][1]===2n&&
      r[0]==="REVIEW"&&r[1]===-1n&&l[0]==="EXACT"&&l[1]===50n&&
      pAdmit(1n,20n)==="EXACT"&&pAdmit(2n,1n)==="REJECTED"&&
      sigma([LIMIT,1n])[0]==="HOLD"&&pi([LIMIT,2n])[0]==="HOLD"&&
      sigma([])[0]==="HOLD"&&experience(1n,0n)[0]==="HOLD"&&
      sigma([1])[0]==="REJECTED"&&sigma(Array(1))[0]==="REJECTED"&&
      precision(101n)[0]==="REJECTED"&&pAdmit(0n,0n)==="REJECTED"&&RELEASE_HOLD;
}
if (!fixture()) throw new Error("BIOMIZZ C7 fixture mismatch");
console.log("BIOMIZZ C7 fixture OK; RELEASE HOLD");
