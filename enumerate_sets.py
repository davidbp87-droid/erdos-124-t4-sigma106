from fractions import Fraction
sets=[]
def rec(start,chosen,sig):
    if len(chosen)==4:
        if sig>=1: sets.append((tuple(chosen),sig))
        return
    d=start
    while True:
        # prune: even adding smallest possible remaining bases cannot reach 1?
        # upper bound: sig + sum_{i=0}^{rem-1} 1/(d+i-1)
        rem=4-len(chosen)
        ub=sig+sum(Fraction(1,d+i-1) for i in range(rem))
        if ub<1: break
        ns=sig+Fraction(1,d-1)
        # minimality: proper subsets sigma<1; since terms positive, need sig<1 before adding 4th,
        # and any 3-subset <1 automatically if total of first 3 chosen... check explicitly at leaf instead
        if len(chosen)<3 and ns>=1:
            # adding larger d only decreases ns, so continue to larger d
            d+=1; continue
        rec(d+1,chosen+[d],ns)
        d+=1
        if d>500: break
rec(3,[],Fraction(0))
# minimality explicit
minsets=[]
for D,s in sets:
    ok=True
    for i in range(4):
        sub=sum(Fraction(1,D[j]-1) for j in range(4) if j!=i)
        if sub>=1: ok=False
    if ok: minsets.append((D,s))
print("total sigma>=1 (pruned enum):",len(sets),"minimal:",len(minsets))
print("sigma==1:",[D for D,s in minsets if s==1])
hi=[(D,s) for D,s in minsets if s>=Fraction(106,100)]
hi.sort(key=lambda t:-t[1])
print("sigma>=1.06:",len(hi))
for D,s in hi: print(D,s,float(s))
