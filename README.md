# Reproducing the classification of optimal local identifying codes in the eight-cube

This repository accompanies Yuta Kawakami's manuscript [The Minimum Size and Classification of Local Identifying Codes in the Binary Eight-Cube](https://github.com/kami9811/q8-local-identifying-codes/blob/e9e553f73ae316c039b9b6e13a71f2a22c9d8c90/manuscript.pdf). The minimum size is 40. Under coordinate permutations and translations there are two optimal classes, with 0 and 16 isolated codewords and 645,120 and 26,880 labelled configurations, respectively.

## Replay the proof

From the repository root or the extracted supplement, use Python 3.10 or later with assertions enabled and a C++17 compiler available as `c++`. The commands below create a Python environment on Linux or macOS and install the version of python-sat used for the reference run.

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install "python-sat==1.9.dev25"
python q8/replay_all.py
```

The driver checks the SHA-256 manifest before building in a temporary directory. It reproduces the parity-cover census, the exclusion of 39 words, the intermediate-isolate exclusions, and the classification and orbit sizes of the two attaining codes. A successful run ends with:

```text
PASS complete classification: optimum 40, two isometry classes, 672000 labelled codes.
```

The [reference output](replay-output.txt) was produced in approximately eight minutes on the arm64 Mac described in [RELEASE.txt](RELEASE.txt). The [proof notes](q8/CLASSIFICATION.md) and [stage guide](q8/README.md) explain the individual searches.

## Check the two explicit codes independently

```sh
python3 independent.py
```

This quick check uses Python's standard library and C++17. It computes all 256 signatures, tests all 1,024 edges for each representative, and checks both stabilizers and orbit sizes. The full replay above also checks minimality and completeness.

## Archived supplement

[Download the manuscript supplement (v1.0.0)](https://github.com/kami9811/q8-local-identifying-codes-reproduction/releases/download/v1.0.0/q8-supplement-v1.0.0.zip). Its SHA-256 is `5f3cd2f58ce863530f7a62193efa9840aa9c1e8e1aa170f01bf1786917881034`. The release asset preserves the exact ZIP prepared for submission. Its files are also individually accessible in this repository. The 16-isolate representative is derived from Steven Minh Phat Duong's published construction. [Source and attribution](ATTRIBUTION.txt)

