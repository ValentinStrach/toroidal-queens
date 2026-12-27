"""Second program for the ranks used in the normal form (note, section 4): determinant in degree 1, ranks in
degrees 2 to h, for the primes p = 3 mod 4 with 7 <= p < 110. Usage: python3 code/ranks_second.py"""
from math import comb
def N(c,d,a,b):  # coeff x^a y^b in (x-y)^c (x+y)^d
    if a<0 or b<0 or a+b!=c+d: return 0
    return sum(comb(c,i)*(-1)**(c-i)*comb(d,a-i) for i in range(0,min(c,a)+1))
def rref(M,p):
    M=[r[:] for r in M];rk=0
    for c in range(4):
        k=next((i for i in range(rk,len(M)) if M[i][c]%p),None)
        if k is None: continue
        M[rk],M[k]=M[k],M[rk];iv=pow(M[rk][c],-1,p);M[rk]=[v*iv%p for v in M[rk]]
        for i in range(len(M)):
            if i!=rk and M[i][c]%p:
                f=M[i][c];M[i]=[(x-f*y)%p for x,y in zip(M[i],M[rk])]
        rk+=1
    return M[:rk]
def rel(p,P,Q,d):
    h=(p-1)//2
    return [N(h,h,h-P+d,h-Q)%p,N(h,h,h-P,h-Q+d)%p,N(h-d,h,h-P,h-Q)%p,N(h,h-d,h-P,h-Q)%p]
pr=[p for p in range(7,110) if all(p%q for q in range(2,p)) and p%4==3]
for p in pr:
    h=(p-1)//2; a,b=rel(p,1,0,1),rel(p,0,1,1); det=(a[2]*b[3]-a[3]*b[2])%p
    ok=True
    for d in range(2,h+1):
        if d%2: ok&=len(rref([rel(p,P,d-P,d) for P in range(d+1)],p))==4
        else:
            rows=[rel(p,P,d-P,d) for P in range(0,d+1,2)]+[[(u+v)%p for u,v in zip(rel(p,P,d-P,d),rel(p,d-P,P,d))] for P in range(d+1)]
            ok&=rref(rows,p)==[[1,p-1,0,0],[0,0,1,p-1]]
    print(p,"det1",det,"ranks ok",ok)
