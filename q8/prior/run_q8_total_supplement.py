"""Replay the Q8 total subclass classification from the companion cover representatives."""
from pathlib import Path
from tempfile import TemporaryDirectory
from collections import Counter
import json,subprocess,sys
D=Path(__file__).resolve().parent

def main():
    py=[sys.executable,'-B']
    subprocess.run(py+['verify_q8_dual_witnesses.py'],cwd=D,check=True)
    H=[set(map(int,r.split()))for r in (D/'q8-hm-even.txt').read_text().splitlines()]
    assert len(H)==len(set(map(frozenset,H)))==240
    V=[x for x in range(256)if x.bit_count()%2==1]
    N=[{y^(1<<i)for i in range(8)}for y in V]
    assert all(len(Q)==16 and all(len(S&Q)==1 for S in N)for Q in H)
    halves={}
    for k,count in [(19,3),(20,42),(21,1052)]:
        halves[k]=[row['words']for row in json.loads((D/f'q8-{k}nonperfect.json').read_text())]
        assert len(halves[k])==count
        assert all(len(set(w))==k and all(S&set(w)for S in N) and not any(h.issubset(w)for h in H)for w in halves[k])
    print('PASS all parity donors are genuine covers and none in the three exceptional lists contains a perfect half.',flush=True)
    out=subprocess.run(py+['q8_total_hperfect.py','40'],cwd=D,check=True,capture_output=True,text=True).stdout
    assert out.splitlines()[-1]=='complete 40 1097';print(out.splitlines()[-1],flush=True)
    with TemporaryDirectory()as tmp:
        exe=Path(tmp)/'pairs';subprocess.run(['c++','-O3','-std=c++17',str(D/'q8_total_pairs.cpp'),'-o',str(exe)],check=True)
        for k,m in [(19,21),(20,20)]:
            cases=Path(tmp)/'case.txt';a=halves[k];b=halves[m]
            cases.write_text(f'{len(a)} {len(b)}\n'+''.join(' '.join(map(str,[len(w),*w]))+'\n'for w in a+b))
            with (D/f'q8-alltotal-{k}-{m}.log').open('w')as s:subprocess.run([str(exe),str(cases),'all'],stdout=s,check=True)
    subprocess.run(py+['verify_q8_total_classes.py'],cwd=D,check=True)
    d=json.loads((D/'Q8-total-40-classes.json').read_text())
    assert len(d['classes'])==1 and d['labelled']==645120 and d['classes'][0]['stabilizer']==16
    print('PASS total 40-sensor subclass, conditional solely on the companion full parity-cover census.',flush=True)
if __name__=='__main__':main()
