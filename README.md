# Erdős #789: explicit upper bounds h(n) ≤ 7 (n ≤ 59), h(n) ≤ 8 (n ≤ 74), h(n) ≤ 9 (n ≤ 88)

**Problem** ([erdosproblems.com/789](https://www.erdosproblems.com/789)). h(n) is the largest k such that every
set A of n integers contains a k-subset B in which equal subset sums force equal sizes:
if a_1+…+a_r = b_1+…+b_s with the a's and b's from B, then r = s.

**Convention** (the one used by Erdős Problem a Day's write-ups, which this code reproduces exactly): a k-set B is
*admissible* when the only solution of Σ ε_i b_i = 0, ε_i ∈ {−1,0,1}, Σ ε_i ≠ 0, is ε = (1,…,1) (B itself
summing to 0). Equivalently, two different subsets of B with equal sums always have equal sizes, except the
pair {∅, B} when ΣB = 0.

**What was known.** Erdős Problem a Day ([write-up of 13 Oct 2026](https://erdosproblemaday.com/day/789-h28-h29-equal-5))
has h(n) = 5 for 20 ≤ n ≤ 29 and a 43-set with no admissible 7-subset, so h(n) ≤ 6 for n ≤ 43
(windows [−32,32] and [−35,35] also stop at 43). We found no published bound at the 8-, 9- or 10-subset level
(checked 24 Dec 2026: the problem page and its attempts, MathMining, GitHub repos Sun16z/erdos789 and coleski/erdos789).

**Which reading.** This is the reading in which the two sides may share elements (equivalently: X and Y are
arbitrary different nonempty subsets of B; then sum(X) = sum(Y) must force |X| = |Y|). It is the literal reading of the
statement and the one the site uses (its count of 83,788 admissible six-subsets of [−26,26] matches it; counting the
empty sum would give 82,452). Every stricter reading, such as counting the empty sum, inherits the bounds below.
Under a *disjoint-sides* reading zero-sum subsets become harmless and these witnesses give no bound (an independent
check finds 761 admissible 8-subsets in the 59-set under that reading). With repeated summands allowed, h ≡ 1.

## Result

Explicit sets (in `witnesses_best.json`) with no admissible k-subset:

| k | size of set | window | consequence |
|---|---|---|---|
| 8 | 59 | [−44,44] | h(n) ≤ 7 for all n ≤ 59 |
| 9 | 74 | [−52,52] | h(n) ≤ 8 for all n ≤ 74 |
| 10 | 88 | [−56,56] | h(n) ≤ 9 for all n ≤ 88 |

Why the consequence holds: admissibility is inherited by subsets (a relation inside B' ⊂ B, extended by zeros, is a
relation inside B other than the all-ones one). So a set with no admissible k-subset has no admissible subset of size
≥ k, and the same holds for each of its n-subsets, n ≤ size.

**What is new:** h(n) ≤ 7 for 44 ≤ n ≤ 59, h(n) ≤ 8 for 60 ≤ n ≤ 74 and h(n) ≤ 9 for 75 ≤ n ≤ 88 (smaller n are
already covered by the site's h(n) ≤ 6 for n ≤ 43).

Each witness was checked by `code/verify_witness.py`, a pure-Python program that shares no code with the search:
it enumerates every k-subset of the witness (with the hereditary pruning explained in its header) and reports 0
admissible k-subsets. Logs in `runs/verify_*.txt`.

An independent referee wrote a separate C checker (`runs/independent_review/chk.c`) and also found 0 admissible
k-subsets in all three witnesses; for k = 8 it also ran a brute force with no pruning (all 2^8 subset sums of every
8-subset of the 59-set). It also re-computed ten window counts of `results.tsv` exactly and found that adding any
missing window element to the k = 8 and k = 9 witnesses creates admissible k-subsets.

## Window maxima (evidence, not part of the claim)

`results.tsv` lists, for each window [−N,N], the largest subset (0 always included) with no admissible k-subset,
found by SAT, and the UNSAT answer for one more element. For k = 6 and 7 our code reproduces the site's
plateaus (29 up to [−26,26] and 43, the same 43-set as the site); k = 7 stays at 43 up to [−40,40]. For k = 8 the
maximum is 59 in both [−44,44] and [−47,47] (but it was also flat at 57 for N = 38 and 41 before growing, so this is
weak evidence of a plateau); for k = 9 and 10 it is still growing at the largest windows we ran (74 at N = 52 and 88
at N = 56), so larger windows will probably give larger sets and better bounds. All SAT runs are in
`runs/maxset_logs.txt`; every window witness is in `witnesses_all_windows.json`.

The UNSAT answers rely on CaDiCaL 1.9.5 (pysat) without proof logging; they are not needed for the bounds above.

## Method

1. `code/adm.c` lists all admissible k-subsets of [−N,N]∖{0} by depth-first search, carrying for every partial
   set the bitmask of (signed sum, Σε) pairs that are reachable; a new element is rejected as soon as it closes a
   relation with Σε ≠ 0 (the final element may close only the whole-set relation).
2. `code/maxset.py N K [start]` turns each admissible k-subset into the clause "not all of these", adds
   "at least M nonzero elements" (sequential counter) and raises M until UNSAT.
3. `code/verify_witness.py K v1 v2 …` independently re-checks a witness.

Controls: admissible-subset counts match the site (16 six-subsets of [−14,14], 0 of [−11,11], 83,788 six-subsets of [−26,26], all with 0 in the window);
the Python checker gives the same counts (e.g. 16 eight-subsets of [−22,22], as adm.c).

## Reproduce

```
gcc -O2 -o adm code/adm.c
pip install python-sat
python3 code/maxset.py 44 8 55      # -> max|S|=59 UNSAT at 60  (~5 min)
python3 code/verify_witness.py 8 $(python3 -c "import json;print(*json.load(open('witnesses_best.json'))['8'])")
```

Computed 24 Dec 2026 on 4 cores (each window ≤ 50 min). Code under MIT licence.

## Second session (independent recheck, 24 Dec 2026)

A separate session, on another machine and without the authors' conversation, reran `code/verify_witness.py 8` on the 59-set in `witnesses_best.json`: 0 admissible 8-subsets. It did not rerun k = 9 and k = 10.
