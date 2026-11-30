"""Replay the one-isolate case using the complete parity-cover faces."""
from ctypes import CDLL,c_int,c_longlong,byref
from collections import Counter
from pathlib import Path
from tempfile import TemporaryDirectory
from replay_new import ROOT,run
def main():
    with TemporaryDirectory() as tmp:
        d=Path(tmp)
        run(['c++','-O3','-std=c++17',ROOT/'face_cases.cpp','-o',d/'faces'])
        run(['c++','-O3','-std=c++17',ROOT/'prior/q8_onehole_join.cpp','-o',d/'join'])
        run(['c++','-O3','-std=c++17','-shared','-fPIC',ROOT/'covers22/slow_cube_canon.cpp','-o',d/'canon.so'])
        canon=CDLL(str(d/'canon.so')).slowcanon;canon.restype=c_longlong
        print(run([d/'faces',ROOT/'q8-16-21-sources.txt',ROOT/'partitions.txt',d/'file',1,1]).strip(),flush=True)
        E=set();O=set();triples=Counter()
        for line in (d/'file').open():
            a=list(map(int,line.split()));k,s,t=a[1:4];p=a[4:4+k];h=a[4+k];triples[k,s,t]+=1
            assert a[-2]==1 and s+t==1
            if s:E.add(tuple(sorted(x^h for x in p)))
            else:
                ar=c_int*k;out=ar();nt=c_longlong();assert canon(8,k,ar(*p),out,byref(nt))>=1
                shift=int(out[0]).bit_count()%2;O.add(tuple(sorted(x^shift for x in out)))
        assert all(k in (20,21) for k,s,t in triples if s)
        assert all(k in (19,20) for k,s,t in triples if t)
        for sets,f in [(E,'e'),(O,'o')]:
            (d/f).write_text(''.join(' '.join(map(str,[len(z),*z]))+'\n' for z in sorted(sets)))
        print(triples,flush=True)
        r=run([d/'join',d/'e',d/'o']);assert len(r.splitlines())==2 and all(l.endswith('compatible 0') for l in r.splitlines())
        print(r.strip(),flush=True)
        print('PASS one isolated word excluded',flush=True)
if __name__=='__main__':main()
