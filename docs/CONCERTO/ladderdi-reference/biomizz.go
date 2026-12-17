// SPDX-License-Identifier: 0BSD
// Source-only C7 witness; RELEASE HOLD.
package main
const limit = ^uint64(0)
type Q struct { N,D uint64 }
func pair(n,d uint64) Q { a,b:=n,d; for b!=0 { a,b=b,a%b }; return Q{n/a,d/a} }
func fold(x []uint64, product bool) (string,uint64) {
 if len(x)>4096 { return "REJECTED",0 }; if len(x)==0 { return "HOLD",0 }
 var v uint64; if product { v=1 }
 for _,k:=range x { if product { if k!=0 && v>limit/k { return "HOLD",0 }; v*=k
 } else { if k>limit-v { return "HOLD",0 }; v+=k } }
 return "EXACT",v
}
func sigma(x []uint64)(string,uint64){return fold(x,false)}
func pi(x []uint64)(string,uint64){return fold(x,true)}
func mean(x []uint64)(string,Q){s,v:=sigma(x);if s!="EXACT"{return s,Q{}};return s,pair(v,uint64(len(x)))}
func experience(a,e uint64)(string,Q){if e==0{return "HOLD",Q{}};return "EXACT",pair(a,e)}
func pigma(e,o uint64)(string,uint64,bool){if e<o{return "REVIEW",o-e,true};if e>o{return "REVIEW",e-o,false};return "EXACT",0,false}
func precision(x uint64)(string,uint64){if x>100{return "REJECTED",0};return "EXACT",100-x}
func pAdmit(n,d uint64)string{if d==0||n>d{return "REJECTED"};return "EXACT"}
func main(){
 x:=[]uint64{1,2,3};s,a:=sigma(x);t,b:=pi(x);u,m:=mean(x);v,r:=experience(1,2);w,g,neg:=pigma(1,2);y,z:=precision(50)
 if s!="EXACT"||a!=6||t!="EXACT"||b!=6||u!="EXACT"||m!=(Q{2,1})||v!="EXACT"||r!=(Q{1,2})||w!="REVIEW"||g!=1||!neg||y!="EXACT"||z!=50||pAdmit(1,20)!="EXACT"||pAdmit(2,1)!="REJECTED"{panic("fixture")}
 s,_=sigma([]uint64{limit,1});t,_=pi([]uint64{limit,2});if s!="HOLD"||t!="HOLD"{panic("overflow")}
}
