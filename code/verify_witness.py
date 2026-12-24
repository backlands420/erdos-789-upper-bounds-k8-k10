#!/usr/bin/env python3
"""Independent check (pure Python, no shared code with adm.c / maxset.py).

Definition used (Erdős #789, convention of erdosproblemaday):
a k-set B of integers is *admissible* when the only solution of
    sum eps_i b_i = 0,  eps_i in {-1,0,1},  sum eps_i != 0
is eps = (1,...,1) (i.e. B itself sums to 0).
Equivalently: two subsets X != Y of B with equal sums always have equal sizes,
except for the pair {emptyset, B} when sum(B) = 0.

Lemma used for pruning: if B is admissible then every proper subset B' of B
is *strictly* admissible (no relation at all with sum eps != 0), because a
relation inside B' is also a relation inside B and differs from (B, empty).

Usage: verify_witness.py K v1 v2 ...   -> prints number of admissible K-subsets (must be 0)
"""
import sys

def main():
    K = int(sys.argv[1]); S = sorted(set(int(a) for a in sys.argv[2:]))
    assert len(S) == len(sys.argv) - 2, "repeated values"
    n = len(S); found = 0; nodes = 0
    # state: dict sum -> size over all subsets of the current partial set
    def rec(start, depth, table):
        nonlocal found, nodes
        nodes += 1
        for i in range(start, n - (K - depth) + 1):
            x = S[i]; last = (depth + 1 == K)
            new = dict(table); ok = True
            for s, c in table.items():
                t = s + x; c2 = c + 1
                if t in table:
                    if table[t] != c2:
                        # only allowed collision: emptyset (size 0) vs whole set (size K), sum 0
                        if not (last and t == 0 and table[t] == 0 and c2 == K):
                            ok = False; break
                    # same size: keep the existing entry
                else:
                    new[t] = c2
            if not ok:
                continue
            if last:
                found += 1
                if found <= 5:
                    print("ADMISSIBLE", path + [x])
            else:
                path.append(x); rec(i + 1, depth + 1, new); path.pop()
    path = []
    rec(0, 0, {0: 0})
    print(f"K={K} |S|={n} admissible K-subsets: {found} (search nodes {nodes})")
    return found

if __name__ == "__main__":
    sys.exit(0 if main() == 0 else 1)
