"""A small isometry transversal for all possible restrictions to the first folded Hamming block."""
from q8_folded_inputs import pts,fold,base
from itertools import permutations,combinations_with_replacement
import sys
def patterns(K):
    H=[pts[int(i)]for i in (base/'q8-folded-inputs.txt').read_text().splitlines()[0].split()]
    sym=set()
    for P in permutations(range(8)):
        X=[sum(1<<P[j] for j in range(8)if x>>j&1) for x in H]
        for z in H:
            J=[fold(y^z^X[0])for y in X]
            if set(J)==set(H):sym.add(tuple(H.index(t)for t in J))
    assert len(sym)==1344
    todo=set(combinations_with_replacement(range(8),K));rep=[]
    while todo:
        d=min(todo);orb={tuple(sorted(p[i]for i in d))for p in sym}
        assert orb<=todo;todo-=orb;rep.append([d.count(i)for i in range(8)])
    print('root types',len(rep),flush=True)
    (base/f'q8-root-{K}.txt').write_text(''.join(' '.join(map(str,row))+'\n'for row in rep))
if __name__=='__main__':patterns(int(sys.argv[1]))

