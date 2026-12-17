// SPDX-License-Identifier: 0BSD
// Source-only C7 witness; RELEASE HOLD.
#[derive(Debug,PartialEq,Eq)] enum Status { Hold, Rejected, Exact, Review }
use Status::*;
fn pair(n:u64,d:u64)->(u64,u64){let(mut a,mut b)=(n,d);while b!=0{let r=a%b;a=b;b=r;}(n/a,d/a)}
fn fold(xs:&[u64],product:bool)->Result<u64,Status>{
 if xs.len()>4096{return Err(Rejected)} if xs.is_empty(){return Err(Hold)}
 let mut v:u64=if product{1}else{0};
 for &x in xs{v=if product{v.checked_mul(x)}else{v.checked_add(x)}.ok_or(Hold)?;} Ok(v)
}
fn sigma(x:&[u64])->Result<u64,Status>{fold(x,false)}
fn pi(x:&[u64])->Result<u64,Status>{fold(x,true)}
fn mean(x:&[u64])->Result<(u64,u64),Status>{Ok(pair(sigma(x)?,x.len() as u64))}
fn experience(a:u64,e:u64)->Result<(u64,u64),Status>{if e==0{Err(Hold)}else{Ok(pair(a,e))}}
fn pigma(e:u64,o:u64)->(Status,i128){let d=e as i128-o as i128;(if d==0{Exact}else{Review},d)}
fn precision(x:u64)->Result<u64,Status>{if x>100{Err(Rejected)}else{Ok(100-x)}}
fn p_admit(n:u64,d:u64)->Status{if d>0&&n<=d{Exact}else{Rejected}}
fn main(){let x=[1,2,3];assert_eq!(sigma(&x),Ok(6));assert_eq!(pi(&x),Ok(6));
 assert_eq!(mean(&x),Ok((2,1)));assert_eq!(experience(1,2),Ok((1,2)));
 assert_eq!(pigma(1,2),(Review,-1));assert_eq!(precision(50),Ok(50));
 assert_eq!(p_admit(1,20),Exact);assert_eq!(p_admit(2,1),Rejected);
 assert_eq!(sigma(&[u64::MAX,1]),Err(Hold));assert_eq!(pi(&[u64::MAX,2]),Err(Hold));}
