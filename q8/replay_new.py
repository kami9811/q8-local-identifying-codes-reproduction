"""Portable full rerun of the new 2--7 isolate obstruction. Python 3.10+, C++17."""
from collections import Counter
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import json, subprocess, tempfile
from half_search import N,ALL,PARITY,bits,mask_of,partition_centers,check
ROOT=Path(__file__).resolve().parent
def run(cmd):
    p=subprocess.run(list(map(str,cmd)),check=True,capture_output=True,text=True)
    return p.stdout+p.stderr

def no_tiny_holes(src):
    checked=0
    for line in src.read_text().splitlines():
        n,_,*F=map(int,line.split())
        if n>20:continue
        P=mask_of(F)
        private={x:0 for x in F}
        for y in PARITY[1]:
            z=P&N[y]
            if z.bit_count()==1:private[z.bit_length()-1]+=1
        choices=[x for x in F if 1<=private[x]<=3]
        for j in range(max(0,n-17),min(3,n-16)+1):
            for removed in combinations(choices,j):
                if sum(private[x] for x in removed)>3:continue
                Q=P^mask_of(removed)
                missing=[y for y in PARITY[1] if not Q&N[y]]
                assert len(missing) not in (1,2,3)
                checked+=1
    return checked

def main():
    src=ROOT/'q8-16-21-sources.txt'
    assert sha256(src.read_bytes()).hexdigest()=='7fffb42ed55c909e9e0aa04a36e1ac0d6651e2d8a6df409b45f892ff4101294b'
    print('tiny-core test',no_tiny_holes(src),'relevant faces tested',flush=True)
    for name,isolates in [('Duong-Q8-40.json',16),('Q8-total-40-pair.json',0)]:
        C=mask_of(json.loads((ROOT/name).read_text())['sensors']);iso=mask_of(x for x in bits(C) if not N[x]&C)
        assert iso.bit_count()==isolates;check(C,iso)
    with tempfile.TemporaryDirectory() as tmp:
        d=Path(tmp);h=d/'parts';a=partition_centers()
        h.write_text(''.join(' '.join(str(x//2) for x in bits(k))+'\n' for k in a))
        assert h.read_bytes()==(ROOT/'partitions.txt').read_bytes()
        for name,files in [('faces',['face_cases.cpp']),('independent',['replay_faces.cpp']),('two',['replay_two.cpp']),('packs',['packing16.cpp','packing_canon.cpp','covers22/slow_cube_canon.cpp'])]:
            run(['c++','-std=c++17','-O3',*[ROOT/f for f in files],'-o',d/name])
        one=run([d/'faces',src,h,d/'halves',2,7]);print(one.strip(),flush=True)
        triples=Counter();pair=[]
        for line in (d/'halves').open():
            vals=list(map(int,line.split()));k,s,t=vals[1:4];assert vals[-2]==1
            triples[k,s,t,1]+=1
            if s+t==2:pair.append(line)
        (d/'two-input').write_text(''.join(pair))
        for (k,s,t,flag) in triples:
            if s+t>=3:assert (40-k,t,s,1) not in triples
        b=run([d/'independent',src,h,21,2,7]);independent={}
        for line in b.splitlines():
            if line.startswith('parents'):continue
            k,s,t,f,n=map(int,line.split());independent[k,s,t,f]=n
        assert independent==triples and sum(triples.values())==3809
        print(b.strip(),flush=True)
        c=run([d/'two',d/'two-input']);assert 'relative tests 62346240 hits 0' in c;print(c.strip(),flush=True)
        c=run([d/'independent',src,h,22,4,7]);assert c.startswith('parents 881252 ') and c.strip().endswith('survivors 0')
        print(c.strip(),flush=True)
        for k,total in [(16,33),(17,4148)]:
            c=run([d/'packs',h,d/'live',k,3,7]);assert 'counted extensions '+str(total)+' evaluated '+str(total)+' survived 0' in c
            assert (d/'live').stat().st_size==0;print(c.strip(),flush=True)
    print('PASS all isolate counts 2 through 7 excluded',flush=True)
if __name__=='__main__':main()

