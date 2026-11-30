"""Small-isolate shapes and the sizes of safe simultaneous deletions."""
from functools import lru_cache
from itertools import combinations
from collections import Counter
import json
from half_search import ROOT,N,bits,mask_of
D=ROOT/'prior'

@lru_cache(None)
def properties(X):
    k=len(X);Nmask={}
    for i,x in enumerate(X):
        for y in bits(N[x]):
            Nmask[y]=Nmask.get(y,0)|(1<<i)
    masks=set(Nmask.values());multi=[m for m in masks if m.bit_count()>=2]
    f=sum(m.bit_count()>=2 for m in Nmask.values())
    @lru_cache(None)
    def c(rem):
        if not rem:return 0
        b=rem&-rem
        return 1+min(c(rem&~m) for m in masks if b&m)
    a=max(r.bit_count() for r in range(1<<k) if not any(m&~r==0 for m in multi))
    return f,c((1<<k)-1),a

def shapes(K,t):
    if t==0:return [()]
    if t<=7:
        return [tuple(sorted(row['words'])) for row in json.loads((D/f'q8-isolate-{t}.json').read_text())]
    f=D/f'q8-s{K}-large-{t}.txt'
    if not f.is_file():return []
    out=[]
    for line in f.open():
        a,b=[int(i,16) for i in line.split()]
        out.append(tuple(x|((x.bit_count()%2)<<7) for x in bits(a|(b<<64))))
    return out

if __name__=='__main__':
    for n in (8,9,10):
        need=256-6*(40-n)-4*((40-n)//3)-n
        for i in range(1,n//2+1):
            j=n-i
            As=Counter(map(properties,shapes(n,i)));Bs=Counter(map(properties,shapes(n,j)))
            cases=Counter()
            for (f,c,a),b in As.items():
                for (g,h,d),e in Bs.items():
                    if f+g<need or c+h<6:continue
                    cases[(c-a,h-d)]+=b*e
            print(n,(i,j),'remaining',sum(cases.values()),'profile',dict(cases),flush=True)

