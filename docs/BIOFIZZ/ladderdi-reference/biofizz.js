// SPDX-License-Identifier: 0BSD
// NONADI source-only reference; no Node/npm admission. FICTION; U16; HOLD.
const uint=x=>Number.isInteger(x)&&x>=0&&x<=65535;
function route(m,i){
 if(!uint(m)||!uint(i)||m>4||i>9)return 10;
 if(m===1||m===3)return 9-i;
 return m===4?(i%2?5+Math.floor(i/2):4-Math.floor(i/2)):i;
}
function append(a,e,p,v){
 if(a.length!==4||e.length!==5||![...a,...e,p,v].every(uint)||!a[0]||e[0]!==a[0]||a[1]===65535||a[3]===65535||e[1]!==a[1]+1||e[2]<=a[2]||e[3]>9||e[4]>3||p>31||v>31)return [2,a];
 if(e[4]!==1||p!==31||v!==31)return [0,a];
 return [1,[a[0],e[1],e[2],a[3]+1]];
}
const a=[1,0,0,0];
for(let m=0;m<5;m++){const ids=Array.from({length:10},(_,i)=>route(m,i));if(new Set(ids).size!==10||ids.some(i=>i>9)||(m===4&&ids.join()!=="4,5,3,6,2,7,1,8,0,9"))throw Error("route");}
for(let m=0;m<10;m++)for(let c=0;c<4;c++)for(let p=0;p<32;p++)for(let v=0;v<32;v++){
 const [s,b]=append(a,[1,1,1,m,c],p,v),ok=c===1&&p===31&&v===31;
 if(s!==(ok?1:0)||b.join()!==(ok?"1,1,1,1":"1,0,0,0"))throw Error("event");
}
if(append(a,[1,0,1,0,1],31,31)[0]!==2||route(5,0)!==10)throw Error("negative");
