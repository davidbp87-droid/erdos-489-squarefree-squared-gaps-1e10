import csv
rows={int(r['N']):r for r in csv.DictReader(open('census.csv'))}
def census(N):
    bs=bytearray(b'\x01')*(N+1); bs[0]=0
    p=2
    while p*p<=N:
        # mark multiples of p^2 for prime p: use simple primality via bs of squares? use sieve primes first
        p+=1
    return None
# independent: sieve primes then mark square multiples
def census2(N):
    lim=int(N**.5)+1; comp=bytearray(lim+1); primes=[]
    for i in range(2,lim+1):
        if not comp[i]:
            primes.append(i)
            if i*i<=lim: comp[i*i::i]=b'\x01'*len(comp[i*i::i])
    sf=bytearray(b'\x01')*(N+1); sf[0]=0
    for p in primes:
        s=p*p; sf[s::s]=b'\x00'*len(sf[s::s])
    cnt=0; last=0; S=0; mg=0; at=0
    for n in range(1,N+1):
        if sf[n]:
            cnt+=1
            if last:
                g=n-last; S+=g*g
                if g>mg: mg,at=g,last
            last=n
    return cnt,S,mg,at
for N in (10,100,1000,10000,100000,1000000,10000000):
    cnt,S,mg,at=census2(N); r=rows[N]
    assert cnt==int(r['count']) and S==int(r['sumsq_gaps_ending_le_N']) and mg==int(r['maxgap']) and at==int(r['maxgap_after']),(N,cnt,S,mg,at,r)
# negative control
cnt,S,mg,at=census2(100000)
assert S+1!=int(rows[100000]['sumsq_gaps_ending_le_N'])
print('PASS 489: independent sieve matches census to 1e7; negative control fails as required')
