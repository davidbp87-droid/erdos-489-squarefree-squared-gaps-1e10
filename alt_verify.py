# alt: direct squarefree test dividing by prime squares only, n<=200000
def primes_upto(n):
    bs=bytearray(b'\x01')*(n+1); bs[0:2]=b'\x00\x00'
    for i in range(2,int(n**.5)+1):
        if bs[i]: bs[i*i::i]=b'\x00'*len(bs[i*i::i])
    return [i for i in range(n+1) if bs[i]]
PS=[p*p for p in primes_upto(447)]
def sf(n):
    return all(n%s for s in PS if s<=n)
vals=[n for n in range(1,200001) if sf(n)]
g=[b-a for a,b in zip(vals,vals[1:])]
print(len(vals),sum(x*x for x in g),max(g))
assert len(vals)==121581
print('ALT PASS 489')
