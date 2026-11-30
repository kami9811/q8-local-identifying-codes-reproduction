"""Complete a full Hamming parity half by repairing its singleton neighbors."""
from itertools import combinations
from functools import lru_cache
from collections import Counter
from pathlib import Path
import json,sys,time
N=[{x^(1<<i)for i in range(8)}for x in range(256)]
def search(O,H,budget):
    tails=sorted(next(iter(t))for h in H if len(t:=N[h]&O)==1)
    R=(1<<len(tails))-1
    M=[];X=[]
    for x in set.union(*(N[t]for t in tails)) - H if tails else []:
        m=sum(1<<i for i,y in enumerate(tails)if x in N[y])
        M.append(m);X.append(x)
    if not R:return H|O
    if budget<1:return None
    orders=sorted(range(len(M)), key=lambda j:-M[j].bit_count())
    best=[]
    for j in orders:
        if not any(M[j]&M[k]==M[j]for k in best):best.append(j)
    M=[M[j]for j in best];X=[X[j]for j in best]
    by=[[i for i,t in enumerate(M)if t&(1<<j)]for j in range(len(tails))]
    @lru_cache(None)
    def cover(R,k):
        if not R:return ()
        if k==0 or R.bit_count()>4*k:return None
        v=min((j for j in range(len(tails))if R & (1<<j)),key=lambda j:len(by[j]))
        for t in by[v]:
            p=cover(R&~M[t],k-1)
            if p is not None:return (X[t],)+p
    found=cover(R,budget)
    if found is not None:return H|O|set(found)
def main(k):
    Hs=[set(map(int,l.split()))for l in Path('q8-hm-even.txt').read_text().splitlines()]
    assert len(Hs)==240 and all(len(H)==16 for H in Hs)
    cases=[]
    # If O already contains H', its 16 matching edges to H each need one extra sensor.
    for m in (19,20,21):
        for a in json.loads(Path(f'q8-{m}nonperfect.json').read_text()):
            cases.append((m,{w^1 for w in a['words']}))
    cases.sort(key=lambda a:abs(a[0]-k/2))
    t=time.monotonic()
    for i,(m,O)in enumerate(cases):
        for H in Hs:
            C=search(O,H,k-m-16)
            if C is None:continue
            sig=[(N[x]|{x})&C for x in range(256)]
            assert min(len(N[x]&C)for x in range(256))>0
            assert all(sig[x]!=sig[y]for x in range(256)for y in N[x])
            Path(f'Q8-total-{len(C)}.json').write_text(json.dumps(dict(n=8,size=len(C),sensors=sorted(C),source='Extended perfect Hamming half plus a small hitting set'),separators=(',',':'))+'\n')
            print('FOUND',len(C),'extra',len(C)-16-m,'O',m,'shape',i,flush=True);return
        if i%100==0:print(i,m,round(time.monotonic()-t,1),flush=True)
    print('complete',k,len(cases),flush=True)
if __name__=='__main__':main(int(sys.argv[1]))
