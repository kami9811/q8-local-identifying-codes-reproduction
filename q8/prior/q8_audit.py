"""Fresh, standard-library + C++17 enumeration proving M^L(Q8)=40. No graph/optimization library."""
from pathlib import Path
from collections import Counter
from itertools import combinations
import ctypes,subprocess,sys,tempfile,shutil,json,time
from q8_folded_inputs import hset,pts
from q8_root_patterns import patterns
BASE=Path(__file__).resolve().parent
def run(cmd,out=None,cwd=None):
    with (open(out,'w') if out else open('/dev/null','w')) as f:
        subprocess.run([str(x)for x in cmd],check=True,stdout=f,cwd=cwd)
def counted(cmd):
    return subprocess.check_output([str(x)for x in cmd],text=True).strip()
def neighborhoods(n):
    return [{x^(1<<j)for j in range(n)}for x in range(1<<n)]
NB=neighborhoods(8)
def holes(E):
    return set(x for x in range(256)if x.bit_count()%2) - set().union(*(NB[x]for x in E))
def red(E):
    E=set(E);return {x for x in E if not NB[x]-set().union(*(NB[y]for y in E-{x}))}
def atmost(S,k):
    if not S:return True
    if not k:return False
    return any(atmost(S-NB[y],k-1)for y in NB[next(iter(S))])
def bits(m):return [j for j in range(m.bit_length())if m>>j&1]
class Canon:
    def __init__(self,lib):
        self.fn=ctypes.CDLL(str(lib)).slowcanon
        self.fn.restype=ctypes.c_longlong
    def __call__(self,n,seq):
        C=tuple(seq);ar=ctypes.c_int*len(C);out=ar();cnt=ctypes.c_longlong()
        aut=self.fn(n,len(C),ar(*C),out,ctypes.byref(cnt))
        return tuple(out),aut
def prove_small(canon):
    # Canonical augmentation of 6-bit subsets under all translations and coordinate permutations.
    from math import comb,factorial
    G=neighborhoods(6);families={()};kernel=Counter();canon8={}
    even=[u for u in range(256)if u.bit_count()%2==0]
    for t in range(1,7):
        level={canon(6,(*C,x))for C in families for x in range(64)if x not in C}
        assert sum(64*factorial(6)//aut for C,aut in level)==comb(64,t)
        families={C for C,a in level}
        for C in families:
            Y=set()
            for x in C:Y^={x}|G[x]
            if len(Y)<len(C)or len(C)+len(Y)>12:continue
            out=list(C)+[64+x for x in Y];S=[x|((x.bit_count()%2)<<7)for x in out]
            key,au=canon(8,S);ct=Counter(y for x in S for y in NB[x]);canon8[key]=(au,sum(k>=2 for k in ct.values()))
    assert sorted((len(s),f)for s,(a,f)in canon8.items())==[(8,29),(12,44)]
    for S,(a,f)in canon8.items():
        if len(S)==8:assert any(NB[z]==set(S)for z in range(256))
    fam={()};maxima=[0]
    for t in range(1,8):
        nxt={canon(8,(*C,x))for C in fam for x in even if x not in C}
        assert sum((128*factorial(8))//aut for C,aut in nxt)==comb(128,t)
        fam={C for C,aut in nxt}
        maxima.append(max(sum(k>=2 for k in Counter(y for x in C for y in NB[x]).values())for C in fam))
    assert maxima==[0,0,2,4,8,11,16,22]
    print('all small isolate sets and all zero syndromes through weight 12 verified',flush=True)
def prove_perfect():
    # Enumerate every 16-cover, folded parity equation at k=0: each row sees exactly one chosen pair.
    D=[sum(1<<i for i,x in enumerate(range(0,128)) if x.bit_count()%2==0 and (x^y).bit_count() in (1,7))for y in pts]
    def visit(todo):
        if not todo:return 1
        return searchrow(todo,todo[0])
    def searchrow(todo,row):
        out=0
        for j in bits(row):
            b=1<<j;hit=[r for r in todo if r&b];ban=0
            for h in hit:ban|=h
            rest=sorted((r&~ban for r in todo if not r&b),key=int.bit_count)
            out+=visit(rest)
        return out
    assert visit(D)==240
def main():
    started=time.monotonic();compiler=shutil.which('c++');assert compiler
    tbl=[240,26880,1491840,55104000,1548022560,35977038720]
    with tempfile.TemporaryDirectory(prefix='localid-q8-')as tmp:
        T=Path(tmp);bins={}
        for name in ('q8_folded_any','q8_verify_profile_orbits','q8_orient','q8_count','q8_faces','q8_pair_check'):
            bins[name]=T/name;run([compiler,'-std=c++17','-O3',BASE/(name+'.cpp'),'-o',bins[name]])
        lib=T/'canon.so';run([compiler,'-std=c++17','-O3','-shared','-fPIC',BASE/'slow_cube_canon.cpp','-o',lib]);canon=Canon(lib)
        prove_perfect();prove_small(canon)
        C=hset()
        folds=T/'blocks';folds.write_text(''.join(' '.join(map(str,row))+'\n'for row in C))
        hm=T/'even';hm.write_text(''.join(' '.join(map(str,[pts[j]^1 for j in row]+[pts[j]^254 for j in row]))+'\n'for row in C))
        assert len(C)==240 and sum(1 for row in C if 0 in row)==30
        for k in range(1,6):
            M=16+k;P=T/'seed';A=T/'ori';rep=BASE/f'q8-{M}orbits.txt'
            args=[bins['q8_folded_any'],folds,k]
            if k==5:
                # Regenerate the subgroup transversal in the temporary checkout.
                import q8_root_patterns as rp
                rp.base=T;(T/'q8-folded-inputs.txt').write_bytes(folds.read_bytes());rp.patterns(k);args+=[T/'q8-root-5.txt']
            run(args,P)
            print(counted([bins['q8_verify_profile_orbits'],k,P,rep]),flush=True)
            run([bins['q8_orient'],k,rep],A)
            s=counted([bins['q8_count'],k,rep,A]);assert int(s.split()[3])==tbl[k],s
            print('cover count',M,tbl[k],flush=True)
        sources=BASE/'q8-16-21-sources.txt';keys={};mass=Counter();P16=None
        for line in sources.read_text().splitlines():
            k,flag,*E=map(int,line.split());assert len(set(E))==k and not holes(E)
            assert all(x.bit_count()%2==0 for x in E)
            key,aut=canon(8,E);assert key not in keys;keys[key]=flag;mass[k]+=5160960//aut
            if k==16:P16=E
            if flag:assert E[:16]==P16 and not holes(E[:16])
            if k<=18:assert flag
            if k<=19:assert all(len(holes(set(E)-{x}))!=1 for x in E)
        assert [mass[k]for k in range(16,22)]==tbl
        print('8807 genuine inequivalent covering representatives, complete mass at every size',flush=True)
        run([sys.executable,BASE/'q8_perfect_check.py'])
        left=T/'left';run([bins['q8_faces'],39,21,hm,sources,left])
        live={}
        for line in left.read_text().splitlines():
            _,k,lo,hi,t,r,B=line.split();v=int(lo,16)|(int(hi,16)<<64)
            E=[2*j+(j.bit_count()%2)for j in bits(v)];C,a=canon(8,E)
            assert len(E)==int(k) and len(holes(E))==int(t)and len(red(E))==int(r)
            assert atmost(red(E),21-(39-len(E)))
            live[C]=(int(t),int(r))
        assert Counter(map(len,live))=={19:13,20:200,21:557},Counter(map(len,live))
        pairs=[]
        for A,(t,r)in live.items():
            for B,(u,s)in live.items():
                if len(A)<len(B)and len(A)+len(B)==39 and t<=s and u<=r:pairs.append([len(A),len(B),*A,*B])
        assert len(pairs)==21;pairfile=T/'pairs'
        pairfile.write_text(''.join(' '.join(map(str,row))+'\n'for row in pairs))
        check=counted([bins['q8_pair_check'],pairfile]);assert check.splitlines()==['pair 19 20 0']*21
        control=json.loads((BASE/'Duong-Q8-40.json').read_text())['sensors'];A=[x for x in control if x.bit_count()%2==0];B=[x^1 for x in control if x.bit_count()%2]
        pairfile.write_text(' '.join(map(str,[len(A),len(B),*A,*B]))+'\n')
        assert 'witness' in counted([bins['q8_pair_check'],pairfile])
        run([sys.executable,BASE/'verify_duong_q8.py'])
        print('all 770 small halves and 21 relative pairs checked; the 40-word positive control passed',flush=True)
    print('exact M^L(8)=40; audit seconds',round(time.monotonic()-started,2),flush=True)
if __name__=='__main__':main()

