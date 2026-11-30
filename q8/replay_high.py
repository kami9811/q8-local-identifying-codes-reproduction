"""Independent symmetry and counting proof for eight to ten isolates, using no SAT."""
from collections import Counter
from ctypes import CDLL,c_int,c_longlong,byref
from itertools import combinations
from math import comb
from pathlib import Path
import json,subprocess,tempfile
from half_search import bits,mask_of,N,PARITY,ROOT
from sparse_isolates import properties

def run(cmd):
    p=subprocess.run(list(map(str,cmd)),capture_output=True,text=True,check=True)
    return p.stdout+p.stderr

def main():
    with tempfile.TemporaryDirectory() as temp:
        d=Path(temp);lib=d/'canon.so'
        print(run(['c++','-O3','-std=c++17','-fPIC','-shared',ROOT/'covers22/slow_cube_canon.cpp','-o',lib]),end='')
        fn=CDLL(str(lib)).slowcanon;fn.restype=c_longlong
        classes={}
        for k in range(1,8):
            cat=json.loads((ROOT/'prior'/f'q8-isolate-{k}.json').read_text());keys=set();mass=0
            items=[];ap=c_int*k
            for row in cat:
                X=tuple(row['words']);assert set(X)<=set(PARITY[0]) and len(set(X))==k
                key=ap();tested=c_longlong();aut=fn(8,k,ap(*X),key,byref(tested));key=tuple(key)
                assert key not in keys and 5160960%aut==0;keys.add(key);mass+=5160960//aut
                f,c,a=properties(X);assert f==row['double'];items.append((X,f,c,a))
            assert mass==comb(128,k);classes[k]=items
            print('isolate sets',k,len(keys),'labelled',mass,flush=True)
        for total in (8,9,10):
            need=256-6*(40-total)-4*((40-total)//3)-total
            for u in range(1,total//2+1):
                t=total-u
                lower=need-max(f for _,f,c,a in classes[u])
                if t<=7:shapes=classes[t]
                else:
                    # Double coverage from one chosen pair is retained by a
                    # random seven-subset with probability 42/(t*(t-1)).
                    shapes=[];seen=set()
                    for seven,f0,_,_ in classes[7]:
                        if f0*t*(t-1)<42*lower:continue
                        once=twice=0
                        for x in seven:twice|=once&N[x];once|=N[x]
                        for add in combinations(set(PARITY[0])-set(seven),t-7):
                            now,multi=once,twice
                            for x in add:multi|=now&N[x];now|=N[x]
                            if multi.bit_count()<lower:continue
                            S=tuple(sorted(seven+add))
                            if S in seen:continue
                            seen.add(S);f,c,a=properties(S);assert f==multi.bit_count()
                            shapes.append((S,f,c,a))
                small=set((f,c,a) for _,f,c,a in classes[u])
                large=set((f,c,a) for _,f,c,a in shapes)
                remainder=[(i,j) for i in small for j in large if i[0]+j[0]>=need and i[1]+j[1]>=6]
                assert all(u==1 and j[2]>=j[1] for i,j in remainder)
                print('mixed',total,u,t,'remaining invariant pairs',remainder,flush=True)
        src=ROOT/'q8-16-21-sources.txt';parts=ROOT/'partitions.txt'
        for label,files in [('faces',['replay_faces.cpp']),('pack',['packing16.cpp','packing_canon.cpp','covers22/slow_cube_canon.cpp'])]:
            run(['c++','-O3','-std=c++17',*[ROOT/f for f in files],'-o',d/label])
        for cap in (21,22):
            report=run([d/'faces',src,parts,cap,8,10]);print(report.strip(),flush=True)
            assert report.strip().endswith('survivors 0')
        for k in (15,16,17):
            report=run([d/'pack',parts,d/'out',k,8,10])
            assert 'survived 0' in report and (d/'out').stat().st_size==0
            print(report.strip(),flush=True)
    print('PASS independent eight-, nine- and ten-isolate exclusion',flush=True)
if __name__=='__main__':main()
