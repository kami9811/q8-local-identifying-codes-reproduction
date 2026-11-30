"""Replay the two isolation endpoints and the small-syndrome obstruction. Python 3.10+, C++17.
Run beside a copy of q8-forty-evidence.zip unpacked in this directory, or within the working tree.
The Glucose/RUP stage additionally needs python-sat.
"""
from pathlib import Path
import json,sys,subprocess,tempfile,shutil
from q8_folded_inputs import base
def run(cmd,**kw):
    return subprocess.run(list(map(str,cmd)),cwd=base,check=True,**kw)
def main():
    with tempfile.TemporaryDirectory()as tmp:
        D=Path(tmp);P=Path(sys.executable)
        def cc(name,target,extra=()):
            run(['c++','-std=c++17','-O3',*extra,base/name,'-o',D/target]);return D/target
        def redirect(cmd,name,inp=None):
            with (D/name).open('w')as o:
                if inp is None:run(cmd,stdout=o)
                else:
                    with (D/inp).open() as f:run(cmd,stdin=f,stdout=o)
            return D/name
        canon=cc('slow_cube_canon.cpp','libcanon.so',['-shared','-fPIC'])
        logs=redirect([cc('q8-max-isolates.cpp','max')],'extreme');run([P,base/'q8_maxisolate_classes.py',logs])
        ck=cc('q8_kernel16.cpp','kernel');raw=redirect([ck],'kernel-raw')
        wrap=lambda src,name:redirect([P,base/'q8_kernel_types.py',canon,src],name)
        K=wrap(raw,'syndromes');assert K.read_bytes()==(base/'q8-kernel16-types.txt').read_bytes()
        (D/'all').write_text('0 0\n'+K.read_text())
        dense=cc('q8_dense_isolates.cpp','dense')
        for s,f in [(11,35),(12,40)]:
            r=redirect([dense,s,f],'raw','all')
            assert wrap(r,'new').read_bytes()==(base/f'q8-dense{s}-types.txt').read_bytes()
        run([P,base/'q8_isolate_unsat.py'])
        print('extremal classification and 11..15 isolate obstruction replayed')
if __name__=='__main__':main()
