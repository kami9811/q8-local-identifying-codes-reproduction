from pathlib import Path
import json, math, subprocess, tempfile
base=Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as tmp:
    binary=Path(tmp)/'audit'
    subprocess.run(['c++','-std=c++17','-O2',base/'word-audit.cpp','-o',binary],check=True)
    classes=0
    for name,expected in [('Duong-Q8-40.json',(256,1024,16,384)),('Q8-total-40-pair.json',(256,1024,0,16))]:
        words=json.loads((base/'q8'/name).read_text())['sensors']
        proc=subprocess.run([binary],input=' '.join(map(str,words)),check=True,capture_output=True,text=True)
        got=tuple(map(int,proc.stdout.split()))
        assert got==expected
        orbit=math.factorial(8)*256//got[-1]
        print(name,got,orbit)
        classes+=orbit
    assert classes==672000
    print('independent positive checks and stabilizers PASS')

