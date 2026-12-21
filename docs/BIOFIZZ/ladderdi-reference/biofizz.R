# SPDX-License-Identifier: 0BSD
# FICTION only; source reference; RELEASE HOLD. Common U16 profile.
uint <- function(x) length(x)==1 && is.numeric(x) && is.finite(x) && x>=0 && x<=65535 && x==floor(x)
route <- function(m,i) {
 if(!uint(m)||!uint(i)||m>4||i>9) return(10)
 if(m==1||m==3) return(9-i)
 if(m==4) return(if(i%%2) 5+floor(i/2) else 4-floor(i/2))
 i
}
append_event <- function(a,e,p,v) {
 if(length(a)!=4||length(e)!=5||!all(vapply(c(a,e,p,v),uint,logical(1)))||
 !uint(p)||!uint(v)||a[1]==0||e[1]!=a[1]||a[2]==65535||a[4]==65535||
 e[2]!=a[2]+1||e[3]<=a[3]||e[4]>9||e[5]>3||p>31||v>31) return(list(2,a))
 if(e[5]!=1||p!=31||v!=31) return(list(0,a))
 list(1,c(a[1],e[2],e[3],a[4]+1))
}
a <- c(1,0,0,0)
for(m in 0:4) {
 ids <- vapply(0:9,function(i) route(m,i),numeric(1))
 stopifnot(all(sort(ids)==0:9))
}
stopifnot(all(vapply(0:9,function(i) route(4,i),numeric(1))==c(4,5,3,6,2,7,1,8,0,9)))
for(m in 0:9) for(c in 0:3) for(p in 0:31) for(v in 0:31) {
 r <- append_event(a,c(1,1,1,m,c),p,v)
 ok <- c==1 && p==31 && v==31
 stopifnot(r[[1]]==as.integer(ok),all(r[[2]]==if(ok) c(1,1,1,1) else a))
}
stopifnot(append_event(a,c(1,0,1,0,1),31,31)[[1]]==2,route(5,0)==10)
cat("BIOFIZZ R fixture OK; RELEASE HOLD\n")
