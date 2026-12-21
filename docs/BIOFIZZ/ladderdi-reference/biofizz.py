# SPDX-License-Identifier: 0BSD
# Python 2/3 source reference. FICTION only; RELEASE HOLD; U16.
def uint(x):
    return isinstance(x,int) and 0 <= x <= 65535
def route(m,i):
    if not uint(m) or not uint(i) or m>4 or i>9: return 10
    if m in (1,3): return 9-i
    if m==4: return 5+i//2 if i%2 else 4-i//2
    return i
def append(a,e,p,v):
    if len(a)!=4 or len(e)!=5 or not all(uint(x) for x in a+e+(p,v)): return (2,a)
    if not a[0] or e[0]!=a[0] or a[1]==65535 or a[3]==65535 or e[1]!=a[1]+1 or e[2]<=a[2] or e[3]>9 or e[4]>3 or p>31 or v>31: return (2,a)
    if e[4]!=1 or p!=31 or v!=31: return (0,a)
    return (1,(a[0],e[1],e[2],a[3]+1))
def fixture():
    a=(1,0,0,0)
    for m in range(5):
        assert sorted(route(m,i) for i in range(10))==list(range(10))
    assert [route(4,i) for i in range(10)]==[4,5,3,6,2,7,1,8,0,9]
    for m in range(10):
        for c in range(4):
            for p in range(32):
                for v in range(32):
                    assert append(a,(1,1,1,m,c),p,v)==((1,(1,1,1,1)) if c==1 and p==31 and v==31 else (0,a))
    assert append(a,(1,0,1,0,1),31,31)==(2,a) and route(5,0)==10
if __name__=="__main__":
    fixture()
    print("BIOFIZZ Python fixture OK; RELEASE HOLD")
