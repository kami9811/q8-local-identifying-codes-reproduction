"""Feasibility of optimal codes with a fixed set of isolated points."""
from pathlib import Path
import sys,time,json
from pysat.card import CardEnc,EncType
from pysat.formula import IDPool
from pysat.solvers import Solver
from q8_optimal_moves import bitseq,clauses,N,allmask
base=Path(__file__).parent
def getpatterns(filename):
    for l in Path(filename).read_text().splitlines():
        a,b=[int(t,16)for t in l.split()]
        yield [i|((i.bit_count()%2)<<7) for i in bitseq(a|(b<<64))]
def problem(S,b):
    S=set(S);s=sum(1<<x for x in S);ban=0
    for x in S:ban|=N[x]
    if s&ban:return [[1],[-1]],{}
    req=[q for q in clauses]+[m for i,m in enumerate(N)if i not in S]
    req={q&~ban for q in req if not q&s}
    req=sorted(req,key=int.bit_count);masks=[]
    for q in req:
        if not any((v&q)==v for v in masks):masks.append(q)
    C=[[i+1 for i in bitseq(m)]for m in masks];ep=[];op=[]
    for x in range(256):
        if x in S or ban>>x&1:continue
        (ep if x.bit_count()%2==0 else op).append(x+1)
    pool=IDPool(start_from=257)
    for L,k in [(ep,40-b-sum(x.bit_count()%2==0 for x in S)),(op,b-sum(x.bit_count()%2==1 for x in S))]:
        if k<0:return [[]],{}
        C.extend(CardEnc.atmost(L,bound=k,vpool=pool,encoding=EncType.totalizer).clauses)
    return C,{'even':ep,'odd':op}
if __name__=='__main__':
    pats=list(getpatterns(sys.argv[1]));j=int(sys.argv[2]);b=int(sys.argv[3]);S=pats[j];C,meta=problem(S,b)
    print('case',j,b,len(C),flush=True);st=time.time()
    with Solver(name='cadical195',bootstrap_with=C)as sat:
        ok=sat.solve();print(ok,sat.accum_stats(),time.time()-st,flush=True)
        if ok:
            selected=set(S)|{v-1 for v in sat.get_model()if v in meta['even']+meta['odd']}
            mask=sum(1<<x for x in selected);assert len(selected)==40 and all(mask&q for q in clauses)and set(x for x in selected if not(N[x]&mask))==set(S)
            print('witness',sorted(selected))
