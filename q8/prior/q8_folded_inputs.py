from itertools import permutations
from pathlib import Path
base=Path(__file__).resolve().parent
def fold(x):return min(x,255^x)
pts=sorted(x for x in range(128) if x.bit_count()%2==1)
even=sorted(x for x in range(128) if x.bit_count()%2==0)
def hset():
    codes=set()
    for p in permutations(range(1,8)):
        # Coordinate zero receives label 0. This suffices on the even parity; add a fixed odd translation.
        sig=[0,*p];code=tuple(i for i,x in enumerate(even) if sum(1 for b in [1,2,4] if (sum(x>>j&1 for j in range(8)if sig[j]&b)%2))==0)
        codes.add(code)
        if len(codes)==30:break
    assert len(codes)==30
    return sorted({tuple(sorted(pts.index(fold(even[i]^y))for i in C)) for C in codes for y in pts})
if __name__=='__main__':
    C=hset();assert len(C)==240 and all(len(c)==8 for c in C)
    (base/'q8-folded-inputs.txt').write_text(''.join(' '.join(map(str,c))+'\n'for c in C))

