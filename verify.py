"""Independent AP checker for two-alphabet constructions. No search code imported."""
from fractions import Fraction
from math import comb
from pathlib import Path
import sys,json

def validate(k,b,S,T):
    assert b>=2 and 0 in T and 0<len(S)<b and (T|S)<=set(range(b))
    def member(n):
        while n>=b:
            n,r=divmod(n,b)
            if r not in S:return False
        return n in T
    # X of terms low. If no low terms, modular AP must be constant.
    for d in range(1,b):
        for a in range(b):
            if a not in S|T:continue
            assert not all((a+i*d)%b in S for i in range(1,k)),(a,d)
    # If two low terms, step <= b-1 and last term < (k-1)b.
    for a in range(b):
        for d in range(1,b-a):
            assert not all(member(a+i*d) for i in range(k)),(a,d)
    return True

def interval(b,S,T,depth=65):
    # Direct recursive integration by independent geometric moment calculation.
    m=len(S)
    q=Fraction
    M=[q(1)]
    for j in range(1,depth+1):
        den=b**(j+1)-m
        num=sum(comb(j,t)*M[t]*sum((b-1-s)**(j-t) for s in S) for t in range(j))
        M.append(num/den)
    scale=10**22
    lo=hi=scale
    for z in T-{0}:
        part=sum(M[j]/(z+1)**(j+1) for j in range(depth+1))*b/(b-m)
        err=q(b,(b-m)*z*(z+1)**(depth+1))
        lo+=int(part*scale);hi+=int((part+err)*scale)+1
    def show(v):return f'{v//scale}.{v%scale:022d}'
    return show(lo),show(hi)

def certify(k,b,S,T):
    validate(k,b,S,T)
    lo,hi=interval(b,S,T)
    return dict(k=k,base=b,suffix=sorted(S),leading=sorted(T),lower=lo,upper=hi)

if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so the certificate checks are active.")
    for k in (8, 9, 10):
        path = Path(__file__).with_name(f"proof{k}.json")
        record = json.loads(path.read_text(encoding="ascii"))
        found = certify(k, record["base"], set(record["suffix"]), set(record["leading"]))
        if found != record:
            raise ValueError(f"{path.name}: certificate mismatch")
        print(f"k={k}: {found['lower']} < reciprocal sum < {found['upper']}")
