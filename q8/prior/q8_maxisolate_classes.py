"""Orbit classification for the maximum-isolate 40-word solutions in Q8."""
import json,sys
from itertools import permutations,product
from collections import Counter
from pathlib import Path
base=Path(__file__).parent
lines=Path(sys.argv[1] if len(sys.argv)>1 else base/'q8-max-isolates.log').read_text().splitlines()
assert lines[0]=='normalized_shapes 1'
S=frozenset(map(int,lines[1].split()[1:]))
raw=[]
for line in lines[2:-1]:
    assert line.startswith('tiling ')
    words=set(S)
    for term in line.split()[1:]:
        a,leaves=term.split(':');x,y=map(int,leaves.split(','));words.update([int(a),x,y])
    raw.append(frozenset(words))
assert len(raw)==len(set(raw))==16
def neighbors(i):return {i^(1<<j) for j in range(8)}
def validate(C):
    closed=[(neighbors(i)|{i})&C for i in range(256)]
    assert len(C)==40 and all(closed) and all(closed[i]!=closed[j]for i in range(256)for j in neighbors(i))
    isolates=frozenset(i for i in C if not neighbors(i)&C)
    assert len(isolates)==16
    return isolates
def coord_map(P):
    return [sum(((x>>j)&1)<<P[j] for j in range(8))for x in range(256)]
def same_orbit(C):
    patterns=set()
    for pairperm in permutations(range(4)):
        for flips in product(range(2), repeat=4):
            perm=[2*pairperm[j//2]+((j%2)^flips[j//2]) for j in range(8)]
            A=coord_map(perm)
            image=[A[x]for x in C]
            for t in S:patterns.add(frozenset(x^t for x in image))
    return patterns
remaining=set(raw);sizes=[]
for C in raw:
    assert validate(C)==S
    if C in remaining:
        orbit=same_orbit(C);assert orbit<=set(raw);remaining-=orbit;sizes.append(len(orbit))
print('normalized maxima',len(raw),'stabilizer orbits',sizes,'labelled count',1680*len(raw))
assert not remaining
D=frozenset(json.loads((base/'Duong-Q8-40.json').read_text())['sensors'])
Z=validate(D);t=min(Z);Z0={x^t for x in Z}
pairs=sorted(x for x in Z0 if bin(x).count('1')==2)
assert len(pairs)==4 and sum(pairs)==255
P=[None]*8
for i,pair in enumerate(pairs):
    for j,k in enumerate(j for j in range(8)if pair>>j&1):P[k]=2*i+j
A=coord_map(P)
assert {A[x^t]for x in Z}==S
N=frozenset(A[x^t] for x in D)
assert N in raw
print('published Duong witness located in the enumerated list',raw.index(N))
