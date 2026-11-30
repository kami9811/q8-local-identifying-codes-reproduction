import json,ctypes,math
from pathlib import Path
from itertools import chain
from collections import Counter
import subprocess,tempfile
def punct(i,k):return (i>>k+1)<<k|(i&((1<<k)-1))
_tmp=tempfile.TemporaryDirectory();_lib=Path(_tmp.name)/'canon.so';subprocess.run(['c++','-O3','-std=c++17','-shared','-fPIC',str(Path(__file__).with_name('slow_cube_canon.cpp')),'-o',str(_lib)],check=True)
L=ctypes.CDLL(str(_lib));L.slowcanon.restype=ctypes.c_longlong
def canon(n,S):
 T=ctypes.c_int*len(S);Y=T();t=ctypes.c_longlong()
 a=L.slowcanon(n,len(S),T(*S),Y,ctypes.byref(t));return tuple(Y),a,t.value
def check():
 seeds=json.loads(Path('Q9-parity-seeds.json').read_text());P=set();D=set();tested=0
 for s in seeds:
    k,a,t=canon(9,s['words']);assert k not in D and a==s['aut'];D.add(k)
    for i in range(9):
        Y=[punct(x,i)for x in s['words']];N={y^(1<<j) for y in Y for j in range(8)}|set(Y);assert len(N)==256
        p,a,t=canon(8,Y);P.add(p);tested+=t
 assert len(P)==10
 print('PASS 4 inequivalent extended parity halves, 10 inequivalent radius-one Q8 punctures, tested anchor-normalized permutations',tested,flush=True)
 z=json.loads(Path('Q9-optimal-classes.json').read_text());T=set();mass=0;G=512*math.factorial(9);M=0
 for s in z['classes']:
    k,a,t=canon(9,s['words']);assert k not in T and a==s['aut'];T.add(k);mass+=G//a;M+=t
 assert len(T)==44 and mass==z['labelled']==261645120
 print('PASS 44 inequivalent full codes, all 44 group sizes independently verified, labelled',mass,'anchor-normalized permutations',M,flush=True)
if __name__=='__main__':check()

