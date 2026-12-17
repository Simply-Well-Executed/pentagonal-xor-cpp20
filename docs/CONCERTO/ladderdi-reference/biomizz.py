# SPDX-License-Identifier: 0BSD
# Python 2/3 source-only C7 witness; RELEASE HOLD.
LIMIT = (1 << 64) - 1
def uint(x):
    return type(x) in (type(0), type(LIMIT)) and 0 <= x <= LIMIT
def pair(n,d):
    a,b=n,d
    while b: a,b=b,a%b
    return n//a,d//a
def fold(xs, product=False):
    if len(xs)>4096 or not all(uint(x) for x in xs): return "REJECTED",None
    if not xs: return "HOLD",None
    v=1 if product else 0
    for x in xs:
        v=v*x if product else v+x
        if v>LIMIT: return "HOLD",None
    return "EXACT",v
def sigma(xs): return fold(xs)
def pi(xs): return fold(xs,True)
def mean(xs):
    s,v=sigma(xs)
    return (s,pair(v,len(xs))) if s=="EXACT" else (s,None)
def experience(a,e):
    if not uint(a) or not uint(e): return "REJECTED",None
    return ("EXACT",pair(a,e)) if e else ("HOLD",None)
def pigma(e,o):
    if not uint(e) or not uint(o): return "REJECTED",None
    return ("REVIEW" if e!=o else "EXACT",e-o)
def precision(loss):
    return ("EXACT",100-loss) if uint(loss) and loss<=100 else ("REJECTED",None)
def p_admit(n,d):
    return "EXACT" if uint(n) and uint(d) and 0<d and n<=d else "REJECTED"
def fixture():
    return (sigma([1,2,3])==("EXACT",6) and pi([1,2,3])==("EXACT",6)
        and mean([1,2,3])==("EXACT",(2,1)) and experience(1,2)==("EXACT",(1,2))
        and pigma(1,2)==("REVIEW",-1) and precision(50)==("EXACT",50)
        and p_admit(1,20)=="EXACT" and p_admit(2,1)=="REJECTED"
        and sigma([LIMIT,1])==("HOLD",None) and pi([LIMIT,2])==("HOLD",None))
if __name__=="__main__":
    if not fixture(): raise SystemExit(1)
    print("BIOMIZZ C7 fixture OK; RELEASE HOLD")
