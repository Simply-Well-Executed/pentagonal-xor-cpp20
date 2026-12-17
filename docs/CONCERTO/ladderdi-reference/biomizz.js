// SPDX-License-Identifier: 0BSD
// NONADI C7 reference: LONGA fixed 64-bit limbs; JEWEL complement witness.
// No arbitrary precision built-in, imports, packages or floating ratios.
// Inspired by OCEANSTREAM_PERT_LONGAS.hpp; distinct representation protocol.
// Each limb is an exact integer in [0,65535]; little-endian order.
"use strict";
const BASE=65536, MAX=65535, RELEASE_HOLD=true;
function longa(x) {
    if (!Array.isArray(x)||x.length!==4) return false;
    for(let i=0;i<4;++i) if(!Number.isInteger(x[i])||x[i]<0||x[i]>MAX)return false;
    return true;
}
function word(x) {
    if (!Number.isSafeInteger(x)||x<0) return null;
    const a=[0,0,0,0];
    for(let i=0;i<4;++i){a[i]=x%BASE;x=Math.floor(x/BASE);}
    return x===0?a:null;
}
function zero(a){return a[0]===0&&a[1]===0&&a[2]===0&&a[3]===0;}
function cmp(a,b){for(let i=3;i>=0;--i)if(a[i]!==b[i])return a[i]<b[i]?-1:1;return 0;}
function jewel(a){return longa(a)?a.map(x=>MAX-x):null;}
function add(a,b){
    const r=[0,0,0,0];let c=0;
    for(let i=0;i<4;++i){const v=a[i]+b[i]+c;r[i]=v%BASE;c=Math.floor(v/BASE);}
    return c?null:r;
}
function sub(a,b){
    if(cmp(a,b)<0)return null;
    const r=[0,0,0,0];let c=0;
    for(let i=0;i<4;++i){let v=a[i]-b[i]-c;c=v<0?1:0;if(c)v+=BASE;r[i]=v;}
    return r;
}
function mul(a,b){
    const r=[0,0,0,0,0,0,0,0];
    for(let i=0;i<4;++i){
        let c=0;
        for(let j=0;j<4;++j){const k=i+j,v=r[k]+a[i]*b[j]+c;r[k]=v%BASE;c=Math.floor(v/BASE);}
        r[i+4]=c;
    }
    return r.slice(4).some(x=>x!==0)?null:r.slice(0,4);
}
// Restoring binary division; five limbs retain the extra remainder bit.
function divmod(a,b){
    if(zero(b))return null;
    const q=[0,0,0,0],r=[0,0,0,0,0],d=b.concat([0]);
    for(let k=63;k>=0;--k){
        const i=Math.floor(k/16),bit=2**(k%16);
        let c=Math.floor(a[i]/bit)%2;
        for(let j=0;j<5;++j){const v=r[j]*2+c;r[j]=v%BASE;c=Math.floor(v/BASE);}
        let ge=true;
        for(let j=4;j>=0;--j)if(r[j]!==d[j]){ge=r[j]>d[j];break;}
        if(ge){
            let borrow=0;
            for(let j=0;j<5;++j){let v=r[j]-d[j]-borrow;borrow=v<0?1:0;if(borrow)v+=BASE;r[j]=v;}
            q[i]+=bit;
        }
    }
    return [q,r.slice(0,4)];
}
function pair(n,d){
    let a=n,b=d;
    while(!zero(b)){const r=divmod(a,b)[1];a=b;b=r;}
    return [divmod(n,a)[0],divmod(d,a)[0]];
}
function fold(xs,product){
    if(!Array.isArray(xs)||xs.length>4096)return ["REJECTED",null];
    if(!xs.length)return ["HOLD",null];
    let v=word(product?1:0);
    for(let i=0;i<xs.length;++i){
        if(!longa(xs[i]))return ["REJECTED",null];
        v=product?mul(v,xs[i]):add(v,xs[i]);
        if(v===null)return ["HOLD",null];
    }
    return ["EXACT",v];
}
function sigma(xs){return fold(xs,false);}
function pi(xs){return fold(xs,true);}
function mean(xs){const [s,v]=sigma(xs);return s==="EXACT"?[s,pair(v,word(xs.length))]:[s,null];}
function experience(a,e){
    if(!longa(a)||!longa(e))return ["REJECTED",null];
    return zero(e)?["HOLD",null]:["EXACT",pair(a,e)];
}
function pigma(e,o){
    if(!longa(e)||!longa(o))return ["REJECTED",null];
    const c=cmp(e,o);return [c===0?"EXACT":"REVIEW",{negative:c<0,magnitude:c<0?sub(o,e):sub(e,o)}];
}
function precision(loss){
    const max=word(100);
    return longa(loss)&&cmp(loss,max)<=0?["EXACT",sub(max,loss)]:["REJECTED",null];
}
function pAdmit(n,d){return longa(n)&&longa(d)&&!zero(d)&&cmp(n,d)<=0?"EXACT":"REJECTED";}
function fixture(){
    const x=[1,2,3].map(word),m=mean(x),e=experience(word(1),word(2)),p=pigma(word(1),word(2));
    const max=[MAX,MAX,MAX,MAX],high=[0,0,0,32768];
    const eq=(a,b)=>longa(a)&&cmp(a,b)===0;
    const dm=divmod(max,high);
    return eq(sigma(x)[1],word(6))&&eq(pi(x)[1],word(6))&&
      m[0]==="EXACT"&&eq(m[1][0],word(2))&&eq(m[1][1],word(1))&&
      e[0]==="EXACT"&&eq(e[1][0],word(1))&&eq(e[1][1],word(2))&&
      p[0]==="REVIEW"&&p[1].negative&&eq(p[1].magnitude,word(1))&&
      eq(precision(word(50))[1],word(50))&&pAdmit(word(1),word(20))==="EXACT"&&
      pAdmit(word(2),word(1))==="REJECTED"&&pAdmit(word(0),word(0))==="REJECTED"&&
      sigma([max,word(1)])[0]==="HOLD"&&pi([max,word(2)])[0]==="HOLD"&&
      eq(pi([max,word(1)])[1],max)&&eq(dm[0],word(1))&&eq(dm[1],[MAX,MAX,MAX,32767])&&
      eq(jewel(jewel(high)),high)&&eq(add(high,jewel(high)),max)&&
      sigma([])[0]==="HOLD"&&sigma([Array(4)])[0]==="REJECTED"&&
      experience(word(1),word(0))[0]==="HOLD"&&RELEASE_HOLD;
}
if(!fixture())throw new Error("BIOMIZZ C7 fixture mismatch");
console.log("BIOMIZZ LONGA JEWEL fixture OK; RELEASE HOLD");
