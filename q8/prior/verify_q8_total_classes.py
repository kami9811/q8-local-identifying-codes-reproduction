"""Canonicalize the positive pairs and compare the full and parity-resolved orbit masses."""
from collections import Counter,defaultdict
from math import factorial
from pathlib import Path
import json
from verify_nine_orbits import canon

def run():
    files=['q8-alltotal-19-21.log','q8-alltotal-20-20.log']
    allpairs=defaultdict(set)
    for f in files:
        lines=Path(f).read_text().splitlines();assert lines[-1].startswith('COMPLETE')
        for line in lines:
            if not line.startswith('FOUND E '):continue
            a,b=line[8:].split(' O ')
            E=tuple(sorted(map(int,a.split())));O=tuple(sorted(map(int,b.split())))
            allpairs[O].add(E)
    G=256*factorial(8);full={};direct=0; H=Counter()
    N=[{v^(1<<i)for i in range(8)}for v in range(256)]
    for O,Es in allpairs.items():
        key,stab,_=canon(8,O);direct+=G//2//stab*len(Es)
        for E in Es:
            C=set(E+O);signature=[(N[x]|{x})&C for x in range(256)]
            assert len(C)==40 and all(N[x]&C for x in range(256)) and all(signature[x]!=signature[y]for x in range(256)for y in N[x])
            k,a,_=canon(8,sorted(C))
            comp=[];left=set(C)
            while left:
                v=left.pop();q=[v];U={v}
                while q:
                    v=q.pop();new=N[v]&left;left-=new;U|=new;q.extend(new)
                comp.append((len(U),sum(len(N[w]&U)for w in U)//2))
            profile=sorted((s,e,num)for (s,e),num in Counter(comp).items())
            if k in full:assert full[k]==(a,profile)
            full[k]=(a,profile);H[k]+=1
    assert direct==sum(G//a for a,p in full.values())
    print('PASS pairs',sum(map(len,allpairs.values())),'distinct contributing odd templates',len(allpairs),'signed-cube equivalence classes',len(full),'labelled double-count',direct)
    for k,(a,p)in full.items():print('stabilizer',a,'components',p,'orbit',G//a,flush=True)
    Path('Q8-total-40-classes.json').write_text(json.dumps(dict(n=8,size=40,labelled=direct,classes=[dict(sensors=k,stabilizer=a,components=p)for k,(a,p)in sorted(full.items())]),separators=(',',':'))+'\n')
if __name__=='__main__':run()
