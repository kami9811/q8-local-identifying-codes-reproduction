"""Replay the complete classification in a temporary copy of the bundled evidence."""
import ctypes
from hashlib import sha256
import json
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT=Path(__file__).resolve().parent

def verify_bridge(root):
    prior=root/'prior'
    for name in ('Duong-Q8-40.json','Q8-total-40-pair.json','q8-16-21-sources.txt'):
        assert (root/name).read_bytes()==(prior/name).read_bytes()
    lib=root/'bridge.so'
    subprocess.run(['c++','-std=c++17','-O3','-fPIC','-shared',root/'covers22/slow_cube_canon.cpp','-o',lib],check=True)
    fn=ctypes.CDLL(str(lib)).slowcanon
    fn.restype=ctypes.c_longlong
    def canonical(words):
        ar=ctypes.c_int*len(words)
        out=ar()
        visited=ctypes.c_longlong()
        aut=fn(8,len(words),ar(*words),out,ctypes.byref(visited))
        assert aut>0
        return tuple(out),aut
    expected={k:set() for k in (19,20,21)}
    for line in (root/'q8-16-21-sources.txt').read_text().splitlines():
        k,perfect,*words=map(int,line.split())
        if k in expected and not perfect:
            expected[k].add(canonical(words)[0])
    for k,count in [(19,3),(20,42),(21,1052)]:
        donors=json.loads((prior/f'q8-{k}nonperfect.json').read_text())
        keys={canonical(row['words'])[0] for row in donors}
        assert keys==expected[k] and len(donors)==len(keys)==count
    for name,stabilizer in [('Duong-Q8-40.json',384),('Q8-total-40-pair.json',16)]:
        words=json.loads((root/name).read_text())['sensors']
        assert canonical(words)[1]==stabilizer
    print('PASS all exceptional donors coincide with the verified cover census; full-code stabilizers 384 and 16.',flush=True)

def main():
    if not __debug__:raise RuntimeError('Assertions must be enabled.')
    manifest=ROOT/'SHA256SUMS'
    for line in manifest.read_text().splitlines():
        digest,path=line.split('  ',1)
        assert sha256((ROOT/path).read_bytes()).hexdigest()==digest,path
    with TemporaryDirectory(prefix='q8-classification-') as tmp:
        dest=Path(tmp)/'q8'
        shutil.copytree(ROOT,dest)
        stages=['prior/q8_audit.py','prior/run_q8_total_supplement.py','prior/q8-extra-replay.py','replay_one.py','replay_new.py','replay_high.py']
        for stage in stages:
            script=dest/stage
            print('REPLAY',stage,flush=True)
            subprocess.run([sys.executable,'-B','-u',script],cwd=script.parent,check=True)
        verify_bridge(dest)
    print('PASS complete classification: optimum 40, two isometry classes, 672000 labelled codes.',flush=True)
if __name__=='__main__':main()

