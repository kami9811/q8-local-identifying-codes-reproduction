"""Exact half-code reduction and search for two isolated codewords in Q8."""
import argparse
from collections import Counter
from itertools import combinations
import json
from pathlib import Path

ROOT=Path(__file__).resolve().parent
N=[sum(1 << (x ^ (1 << j)) for j in range(8)) for x in range(256)]
PARITY=[[x for x in range(256) if x.bit_count()%2==p] for p in range(2)]
ALL=[sum(1<<x for x in vertices) for vertices in PARITY]
FULL=(1<<256)-1

def bits(mask):
    while mask:
        b=mask & -mask
        yield b.bit_length()-1
        mask ^= b

def mask_of(values):
    return sum(1<<v for v in values)

def partition_centers():
    # All translated extended Hamming codes, directly enumerated as kernels
    # with columns labelled by the eight elements of F2^3 in all orders.
    from itertools import permutations
    centers=set()
    for p in permutations(range(1,8)):
        labels=(0,)+p
        kernel=tuple(x for x in PARITY[0] if not any(sum((x>>j)&1 for j in range(8) if labels[j]&b)%2 for b in (1,2,4)))
        centers.add(kernel)
        if len(centers)==30:break
    parts={mask_of(x^v for x in H) for H in centers for v in PARITY[0]}
    assert len(parts)==240
    for h in parts:
        assert sum(N[x] for x in bits(h))==ALL[1] and h.bit_count()==16
    return sorted(parts)

def input_cases():
    # The catalogue uses even centers. In role O these are relabelled odd centers
    # by a global translation if desired; all constraints are parity symmetric.
    for j,line in enumerate((ROOT/'q8-16-21-sources.txt').read_text().splitlines()):
        size, _, *words=map(int,line.split())
        P=mask_of(words)
        singles={v:0 for v in words}
        for y in PARITY[1]:
            adj=P&N[y]
            if adj.bit_count()==1:
                singles[adj.bit_length()-1]|=1<<y
        if size<=19:
            red=[v for v in words if not singles[v]]
            for u,v in combinations(red,2):
                if (u^v).bit_count()==2:
                    yield ('E',j,u,v),P, (1<<u)|(1<<v),0
        for v,priv in singles.items():
            if 15<=size-1<=20 and priv.bit_count()==2:
                a,b=bits(priv)
                assert (a^b).bit_count()==2
                yield ('O',j,v,-1),P^(1<<v),0,priv

def constraints(P, same_iso, opp_iso):
    # P is fixed on even vertices; select the odd half. Each isolated word is
    # prescribed. N(x) XOR N[y] signature constraints reduce to excluding
    # a single neighbor whenever the opposite endpoint sees no other P word.
    ban=0
    for v in bits(same_iso):ban |= N[v]
    if opp_iso&ban:return
    if mask_of(x for x in PARITY[1] if not N[x]&P)!=opp_iso:return
    req=set()
    for v in PARITY[0]:
        if not ((same_iso>>v)&1):req.add(N[v])
        for y in bits(N[v]):
            if not (N[y]&P&~(1<<v)):
                req.add(N[v]&~(1<<y))
    req={r&~ban for r in req if not r&opp_iso}
    if 0 in req:return
    return req

def bin_lower_bound(P,same_iso,opp_iso,parts):
    # Per closed-edge clauses the number of additional words needed in N(v)
    # is 0, 1, or 2. Any perfect bin partition gives a valid additive bound.
    ban=0
    for x in bits(same_iso):ban|=N[x]
    one=two=0
    allowed=ALL[1]&~ban
    for x in PARITY[0]:
        forced=N[x]&opp_iso
        bad=mask_of(y for y in bits(N[x]) if not (N[y]&P&~(1<<x)))
        if (same_iso>>x)&1:
            if bad:return 999
            continue
        if forced.bit_count()>=2 or forced&~bad:continue
        choices=N[x]&allowed&~opp_iso
        if forced:
            if not choices:return 999
            one|=1<<x
        elif choices&~bad:one|=1<<x
        elif choices.bit_count()>=2:one|=1<<x;two|=1<<x
        else:return 999
    return opp_iso.bit_count()+max((g&one).bit_count()+(g&two).bit_count() for g in parts)

def prepare(out):
    parts=partition_centers();counts=Counter();passed=Counter()
    with out.with_suffix('.tmp').open('w') as f:
        for key,P,S,T in input_cases():
            k=P.bit_count();counts[key[0],k]+=1
            if bin_lower_bound(P,S,T,parts)>40-k:continue
            passed[key[0],k]+=1
            print(json.dumps([key,hex(P),hex(S),hex(T)]),file=f)
    out.with_suffix('.tmp').replace(out)
    print('input representatives with multiplicity', sorted(counts.items()))
    print('passed partition bound',sorted(passed.items()))

def check(C,isolates):
    selected=list(bits(C));assert len(selected)==40
    signatures=[((1<<x)|N[x])&C for x in range(256)]
    assert all(signatures)
    assert all(signatures[x]!=signatures[x^(1<<i)] for x in range(256) for i in range(8))
    assert mask_of(x for x in selected if not N[x]&C)==isolates

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--output',type=Path,default=ROOT/'two_cases.jsonl')
    prepare(parser.parse_args().output)
