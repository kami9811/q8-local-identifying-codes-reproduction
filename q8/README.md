# Optimal local identifying codes in the eight-cube

A local identifying code is a set of vertices whose intersections with all closed neighborhoods are nonempty and distinguish the endpoints of every edge. In the binary eight-cube the minimum size is 40. There are precisely two isometry classes at this size, one with zero isolated codewords and one with sixteen.

| Isolated codewords | Explicit example | Stabilizer order | Labelled codes |
|---:|---|---:|---:|
| 0 | `Q8-total-40-pair.json` | 16 | 645,120 |
| 16 | `Duong-Q8-40.json` | 384 | 26,880 |

`CLASSIFICATION.md` gives the proof of the new intermediate-isolate exclusion and an independent calculation for eight to ten isolates. The proofs and catalogues for the earlier optimum and endpoint computations are under `prior/`. The word “earlier” designates a preceding calculation in this project. Duong's explicit example was already published in the [archived construction](https://doi.org/10.5281/zenodo.24335625).

## Replay

Use Python 3.10 or later, a C++17 compiler named `c++`, and the `python-sat` package with Glucose4 and Minisat22 for the eleven- and twelve-isolate certificates. On Linux or macOS, unpack this directory and run the command below from it. The driver verifies the SHA-256 manifest and runs the stages in a temporary directory. Use the standard Python interpreter with assertions enabled.

```sh
python3 replay_all.py
```

For just the new exclusion of two through seven isolated codewords use `python3 replay_new.py`. The independent eight-to-ten proof runs with `python3 replay_high.py`. These two stages require only Python's standard library and C++17.

