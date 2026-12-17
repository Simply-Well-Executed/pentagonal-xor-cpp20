# SPDX-License-Identifier: 0BSD
# Source-only C7 witness; exact safe-integer subset (2^53-1); RELEASE HOLD.
limit <- 2^53-1
uint <- function(x) length(x)==1 && is.finite(x) && x>=0 && x<=limit && x==floor(x)
pair <- function(n,d) { a<-n;b<-d;while(b!=0){r<-a%%b;a<-b;b<-r};c(n/a,d/a) }
fold <- function(x,product=FALSE) {
 if(length(x)>4096 || !all(vapply(x,uint,logical(1)))) return(list("REJECTED",NULL))
 if(!length(x)) return(list("HOLD",NULL))
 v<-if(product) 1 else 0
 for(k in x){if(product){if(k!=0 && v>floor(limit/k))return(list("HOLD",NULL));v<-v*k}
 else{if(k>limit-v)return(list("HOLD",NULL));v<-v+k}}
 list("EXACT",v)
}
sigma <- function(x) fold(x)
pi7 <- function(x) fold(x,TRUE)
mean7 <- function(x){r<-sigma(x);if(r[[1]]=="EXACT")r[[2]]<-pair(r[[2]],length(x));r}
experience <- function(a,e){if(!uint(a)||!uint(e))return(list("REJECTED",NULL));if(e==0)return(list("HOLD",NULL));list("EXACT",pair(a,e))}
pigma <- function(e,o){if(!uint(e)||!uint(o))return(list("REJECTED",NULL));list(if(e==o)"EXACT" else "REVIEW",e-o)}
precision <- function(x){if(!uint(x)||x>100)return(list("REJECTED",NULL));list("EXACT",100-x)}
p_admit <- function(n,d) if(uint(n)&&uint(d)&&d>0&&n<=d)"EXACT" else "REJECTED"
stopifnot(identical(sigma(c(1,2,3)),list("EXACT",6)),identical(pi7(c(1,2,3)),list("EXACT",6)),
 identical(mean7(c(1,2,3)),list("EXACT",c(2,1))),identical(experience(1,2),list("EXACT",c(1,2))),
 identical(pigma(1,2),list("REVIEW",-1)),identical(precision(50),list("EXACT",50)),
 p_admit(1,20)=="EXACT",p_admit(2,1)=="REJECTED")
