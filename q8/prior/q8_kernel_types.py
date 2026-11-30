"""Normalize kernel sets or isolate patterns in seven-bit parity coordinates."""
from pathlib import Path
import sys,ctypes
from math import factorial
from collections import Counter
def members(m):
    while m:b=m&-m;yield b.bit_length()-1;m^=b
def main():
    lib=ctypes.CDLL(sys.argv[1]);lib.slowcanon.restype=ctypes.c_longlong
    unique={};bylen=Counter()
    for l in open(sys.argv[2]):
        x,y=map(lambda s:int(s,16),l.split())
        V=[i|((i.bit_count()%2)<<7)for i in members(x|(y<<64))];A=ctypes.c_int*len(V);out=A();cnt=ctypes.c_longlong()
        stab=lib.slowcanon(8,len(V),A(*V),out,ctypes.byref(cnt));k=tuple(out)
        unique[k]=stab;bylen[len(V)]+=1
    for V,st in sorted(unique.items(),key=lambda item:(len(item[0]),item[0])):
        m=sum(1<<(u%128)for u in V);print(f'{m%(1<<64):016x} {m>>64:016x}')
    print('types',Counter(map(len,unique)),'observed',bylen,'total labelled on parity',{k:sum(128*factorial(8)//s for v,s in unique.items()if len(v)==k) for k in bylen},file=sys.stderr)
if __name__=='__main__':main()
