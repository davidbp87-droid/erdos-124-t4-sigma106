#!/usr/bin/env python3
"""Independent verifier for Erdős #124 T_k(D) claims (sigma>1).
Different implementation from solver.c: Python big-int bitset, powers in
reverse order, exact Fraction arithmetic. Usage:
  verify_indep.py D1,D2,... k T m
Exit 0 and print PASS iff all checks hold; exit 1 on any failure.
Checks: sigma>1; m-th prefix sum Sm; T not a subset sum of first m powers
(all powers <=T are among first m, checked); [T+1, floor(Sm/2)] all subset
sums of first m (complement symmetry gives [ceil(Sm/2), Sm-T-1]);
Graham tail a_{r+1} <= S_r-2(T+1)+1 for all r>=m with a_{r+1}<A0 exact,
and analytic bound beyond A0=(Ck+2T+1)/(sigma-1).
"""
import sys
from fractions import Fraction
from math import ceil

def powers(D,k,cap):
    out=[]
    for d in D:
        p=d**k
        while p<=cap:
            out.append(p)
            if p>cap//d: break
            p*=d
    return sorted(out)

def main():
    D=[int(x) for x in sys.argv[1].split(',')]
    k=int(sys.argv[2]); T=int(sys.argv[3]); m=int(sys.argv[4])
    M=T+1
    sigma=sum(Fraction(1,d-1) for d in D)
    Ck=sum(Fraction(d**k,d-1) for d in D)
    if sigma<=1:
        print("FAIL sigma<=1"); return 1
    A0=ceil((Ck+2*M-1)/(sigma-1))
    ap=powers(D,k,max(A0,10**7))
    if m>len(ap):
        print("FAIL m beyond powers"); return 1
    pref=[0]
    for a in ap: pref.append(pref[-1]+a)
    Sm=pref[m]
    # all powers <=T among first m
    if sum(1 for a in ap if a<=T)>m:
        print("FAIL powers <=T not within first m"); return 1
    # tail exact for r>=m, a_{r+1}=ap[r] < A0 (analytic beyond)
    for r in range(m,len(ap)):
        if ap[r]>=A0: break
        if ap[r] > pref[r]-2*M+1:
            print(f"FAIL tail r={r} a={ap[r]} Sr={pref[r]}"); return 1
    # subset sums of first m, reverse order, Python int bitset truncated
    X=Sm//2
    mask=(1<<(X+1))-1
    B=1
    for a in reversed(ap[:m]):
        if a<=X:
            B=(B|(B<<a))&mask
    if (B>>T)&1:
        print("FAIL T representable"); return 1
    # coverage [M,X]: bits all 1
    seg=(B>>M)&((1<<(X-M+1))-1)
    if seg!=(1<<(X-M+1))-1:
        # find first gap
        inv=(~seg)&((1<<(X-M+1))-1)
        gap=M+(inv&-inv).bit_length()-1
        print(f"FAIL coverage gap at {gap}"); return 1
    print(f"PASS D={D} k={k} T={T} m={m} Sm={Sm} A0={A0} sigma={sigma}")
    return 0

if __name__=="__main__":
    sys.exit(main())
