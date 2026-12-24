#!/usr/bin/env python3
"""Largest S in [-N,N] (0 included) with no admissible K-subset, via SAT (CaDiCaL through pysat).
Usage: maxset.py N K [start_M]. Prints the max size, a witness, and UNSAT at max+1."""
import sys, subprocess, itertools
from pysat.solvers import Cadical195
from pysat.card import CardEnc, EncType
from pysat.formula import IDPool
N=int(sys.argv[1]); K=int(sys.argv[2]); start=int(sys.argv[3]) if len(sys.argv)>3 else 0
out=subprocess.run(['./adm',str(N),str(K),'p'],capture_output=True,text=True,check=True).stdout.split('\n')
sets=[list(map(int,l.split())) for l in out if l.strip()]
vals=[v for v in range(-N,N+1) if v]
var={v:i+1 for i,v in enumerate(vals)}
pool=IDPool(start_from=len(vals)+1)
clauses=[[-var[v] for v in s] for s in sets]
best=None; M=max(start-1,1)   # M counts nonzero elements; total size = M+1 (with 0)
while True:
    card=CardEnc.atleast(lits=list(var.values()),bound=M,vpool=pool,encoding=EncType.seqcounter)
    with Cadical195(bootstrap_with=clauses+card.clauses) as s:
        if s.solve():
            m=s.get_model(); S=[0]+[v for v in vals if m[var[v]-1]>0]
            best=S; M=len(S)  # next try: one more nonzero than found
        else:
            if best is None:
                print(f"N={N} K={K} admissibleKsets={len(sets)} UNSAT already at {M+1} (start too high)"); break
            print(f"N={N} K={K} admissibleKsets={len(sets)} max|S|={len(best)} UNSAT at {M+1}")
            print("witness:",best); break
