// SPDX-License-Identifier: 0BSD
// FICTION only; source reference; RELEASE HOLD; U16.
package main
func route(m,i uint16) uint16 {
 if m>4||i>9{return 10}; if m==1||m==3{return 9-i}
 if m==4{if i%2==1{return 5+i/2};return 4-i/2};return i
}
func appendEvent(a [4]uint16,e [5]uint16,p,v uint16)(uint16,[4]uint16){
 if a[0]==0||e[0]!=a[0]||a[1]==65535||a[3]==65535||e[1]!=a[1]+1||e[2]<=a[2]||e[3]>9||e[4]>3||p>31||v>31{return 2,a}
 if e[4]!=1||p!=31||v!=31{return 0,a};return 1,[4]uint16{a[0],e[1],e[2],a[3]+1}
}
func main(){
 a:=[4]uint16{1,0,0,0}; centre:=[10]uint16{4,5,3,6,2,7,1,8,0,9}
 for m:=uint16(0);m<5;m++{seen:=uint16(0);for i:=uint16(0);i<10;i++{id:=route(m,i);if id>9||seen&(1<<id)!=0||(m==4&&id!=centre[i]){panic("route")};seen|=1<<id};if seen!=1023{panic("coverage")}}
 for m:=uint16(0);m<10;m++{for c:=uint16(0);c<4;c++{for p:=uint16(0);p<32;p++{for v:=uint16(0);v<32;v++{
 s,b:=appendEvent(a,[5]uint16{1,1,1,m,c},p,v);ok:=c==1&&p==31&&v==31
 if ok {if s!=1||b!=[4]uint16{1,1,1,1}{panic("accept")}}else if s!=0||b!=a{panic("hold")}
 }}}}
 s,b:=appendEvent(a,[5]uint16{1,0,1,0,1},31,31);if s!=2||b!=a||route(5,0)!=10{panic("negative")}
 println("BIOFIZZ Go fixture OK; RELEASE HOLD")
}
