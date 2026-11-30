"""Independent direct checks of the public witness of Duong, Zenodo 24335625."""
from collections import Counter
from hashlib import md5
import json
from pathlib import Path

def verify(data):
    sensors = set(data['sensors'])
    assert len(sensors) == 40 and all(0 <= x < 256 for x in sensors)
    transcribed = ''.join(format(x, '08b') + '\n' for x in sorted(sensors))
    assert md5(transcribed.encode('ascii')).hexdigest() == data['original_md5']
    neighbors = [{x ^ (1 << j) for j in range(8)} for x in range(256)]
    signatures = [(neighbors[x] | {x}) & sensors for x in range(256)]
    assert all(signatures)
    edges = sum(signatures[x] != signatures[y]
                for x in range(256) for y in neighbors[x] if x < y)
    assert edges == 1024
    histogram = Counter(len(neighbors[x] & sensors) for x in sensors)
    undominated = [x for x in range(256) if neighbors[x].isdisjoint(sensors)]
    print('PASS original MD5, 40 sensors, 256 closed neighborhoods,',
          edges, 'distinguished edges; sensor degrees', dict(sorted(histogram.items())),
          'undominated under open neighborhoods', undominated)
    return undominated

if __name__ == '__main__':
    verify(json.loads(Path(__file__).with_name('Duong-Q8-40.json').read_text()))
