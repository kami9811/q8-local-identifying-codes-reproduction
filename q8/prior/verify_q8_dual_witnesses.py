"""Verify the two inequivalent optimal Q8 examples directly, with no dependencies."""
from pathlib import Path
from collections import Counter
from hashlib import md5
import json
D=Path(__file__).resolve().parent

def measure(name):
    data=json.loads((D/name).read_text());C=set(data['sensors'])
    assert len(C)==40 and C<=set(range(256))
    if 'original_md5'in data:
        src=''.join(f'{x:08b}\n'for x in sorted(C))
        assert md5(src.encode('ascii')).hexdigest()==data['original_md5']
    N=[{x^(1<<i)for i in range(8)}for x in range(256)]
    closed=[(N[x]|{x})&C for x in range(256)]
    assert all(closed)
    assert sum(closed[x]!=closed[y]for x in range(256)for y in N[x]if x<y)==1024
    open_hist=Counter(len(row&C)for row in N)
    sensor_hist=Counter(len(N[x]&C)for x in C)
    print(name,'PASS every closed ball and all 1,024 edges; open degrees of sensors',dict(sorted(sensor_hist.items())),flush=True)
    return open_hist,sensor_hist

if __name__=='__main__':
    o,s=measure('Duong-Q8-40.json');assert o[0]==s[0]==16
    o,s=measure('Q8-total-40-pair.json');assert o=={1:192,2:64}and s=={1:24,2:16}
