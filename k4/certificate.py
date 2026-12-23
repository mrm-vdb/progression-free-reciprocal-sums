"""Exact bounds. Input certificate must also pass reverse_verify.exe."""
from fractions import Fraction as Q
from math import comb
from pathlib import Path
import sys
S={0,1,2,4,5,9,10,11,14,16,17,18,21,24,30,37,39,41,42,45,47}
B=55
m=len(S)
T=10**23
N=74
mom=[Q(1)]
masses=[sum((B-s-1)**n for s in S) for n in range(N+1)]
for n in range(1,N+1):
    mom.append(sum(comb(n,j)*mom[j]*masses[n-j] for j in range(n))/(B**(n+1)-m))
a,b=mom[1].as_integer_ratio()

def bracket(z):
    if z>=100000:
        q=z+1
        den=(B-m)*b*q*q
        val=(B*T*(q*b+a))//den
        err=(B*T)//((B-m)*z*q*q)
        return val,val+err+2
    k=N if z<=12 else 24 if z<100 else 10
    x=Q(0)
    for j in range(k,-1,-1):x=(x+mom[j])/(z+1)
    factor=Q(B*T,B-m)
    return int(x*factor),int(factor*(x+Q(1,z*(z+1)**(k+1))))+1

def show(x):return f'{x//T}.{x%T:023d}'

def check(path):
    X,U=(list(map(int,l.split())) for l in Path(path).read_text('ascii').splitlines())
    assert len(set(X))==len(X) and all(x>0 and x%B not in S for x in X)
    assert len(set(U))==len(U) and all(u>0 for u in U)
    for u in list(U):
        while u:
            assert u%B in S
            u//=B
            assert u not in U
    lo=hi=T
    for z in sorted(S-{0})+X:
        p,q=bracket(z)
        lo+=p;hi+=q
    for z in U:
        p,q=bracket(z)
        lo-=q;hi-=p
    return dict(certificate=str(path),roots=len(X),deletions=len(U),max_root=max(X),lower=show(lo),upper=show(hi))

if __name__=='__main__':
    for p in sys.argv[1:]:print(check(p))
