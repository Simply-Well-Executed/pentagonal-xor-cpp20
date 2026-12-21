// SPDX-License-Identifier: 0BSD
// FICTION only; source reference; RELEASE HOLD. Common U16 profile.
fn route(m:u16,i:u16)->u16 {
 if m>4||i>9 {return 10}
 match m {1|3=>9-i,4=>if i%2==1 {5+i/2}else{4-i/2},_=>i}
}
fn append(a:[u16;4],e:[u16;5],p:u16,v:u16)->(u16,[u16;4]){
 if a[0]==0||e[0]!=a[0]||a[1]==u16::MAX||a[3]==u16::MAX||
 e[1]!=a[1]+1||e[2]<=a[2]||e[3]>9||e[4]>3||p>31||v>31{return (2,a)}
 if e[4]!=1||p!=31||v!=31{return (0,a)}
 (1,[a[0],e[1],e[2],a[3]+1])
}
fn main(){
 let a=[1,0,0,0];
 for m in 0..5 {let mut seen=0u16;for i in 0..10 {let id=route(m,i);assert!(id<10&&seen&(1<<id)==0);seen|=1<<id;}assert_eq!(seen,1023);}
 assert_eq!(core::array::from_fn::<_,10,_>(|i|route(4,i as u16)),[4,5,3,6,2,7,1,8,0,9]);
 for m in 0..10 {for c in 0..4 {for p in 0..32 {for v in 0..32 {
 let ok=c==1&&p==31&&v==31;
 assert_eq!(append(a,[1,1,1,m,c],p,v),if ok {(1,[1,1,1,1])}else{(0,a)});
 }}}}
 assert_eq!(append(a,[1,0,1,0,1],31,31),(2,a));assert_eq!(route(5,0),10);
 println!("BIOFIZZ Rust fixture OK; RELEASE HOLD");
}
