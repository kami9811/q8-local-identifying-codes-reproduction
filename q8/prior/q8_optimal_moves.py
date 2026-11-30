"""Exact replacement neighborhood of two extremal Q8 examples."""
from pathlib import Path
import json,itertools
base=Path(__file__).parent
def getmask(xs):return sum(1<<i for i in xs)
N=[getmask(x^(1<<j) for j in range(8))for x in range(256)]
closed=[(1<<i)|n for i,n in enumerate(N)]
clauses=sorted(set(closed+[closed[i]^closed[i^(1<<j)]for i in range(256)for j in range(8)]))
allmask=(1<<256)-1
def bitseq(z):
    while z:
        m=z&-z;yield m.bit_length()-1;z^=m
def double_moves(C,k=2):
    old=list(bitseq(C));hi=[];priv={i:[] for i in old}
    for q in clauses:
        D=C&q;assert D
        t=D.bit_count()
        if t==1:priv[next(bitseq(D))].append(q)
        if t==2:hi.append((D,q))
    assert all(priv.values())
    hist={};examples={}
    for a,b in itertools.combinations(old,2):
        drop=(1<<a)|(1<<b);req=priv[a]+priv[b]+[v for d,v in hi if d==drop]
        # Any two replacements must hit the first unmet clause.
        req.sort(key=int.bit_count)
        searched=set()
        for x in bitseq(req[0]&~C):
            tx=1<<x
            unhit=[q for q in req if not q&tx]
            assert unhit # replacement by one would give size 39
            rest=allmask&~C&~tx
            for q in unhit:rest&=q
            for y in bitseq(rest):
                pair=tx|(1<<y)
                if pair in searched:continue
                searched.add(pair);D=C^drop^pair
                assert all(D&q for q in clauses)
                cnt=sum(not(N[i]&D)for i in bitseq(D))
                hist[cnt]=hist.get(cnt,0)+1;examples.setdefault(cnt,list(bitseq(D)))
    one={}
    for a in old:
        opts=allmask&~C
        for q in priv[a]:opts&=q
        for x in bitseq(opts):
            D=C^(1<<a)^(1<<x)
            assert all(D&q for q in clauses);cnt=sum(not(N[i]&D)for i in bitseq(D))
            one[cnt]=one.get(cnt,0)+1;examples.setdefault(cnt,list(bitseq(D)))
    return one,hist,examples
if __name__=='__main__':
    samples=[json.loads((base/'Duong-Q8-40.json').read_text())['sensors']]
    d=json.loads((base/'Q8-total-40-pair.json').read_text())
    samples.append(d['sensors'] if 'sensors'in d else d['code'])
    for i,C in enumerate(samples):
        x,y,z=double_moves(getmask(C));print(i,'one exchange',x,'two',y)
        for k,c in z.items():print('example',k,c)
