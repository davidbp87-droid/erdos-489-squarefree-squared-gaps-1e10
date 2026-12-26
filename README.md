# Erdős Problem #489 — squared gaps of squarefree numbers to 10^10

> **Correction / citation update (2026-12-26).** README correction (submission sf0n3b): 47,255,689,927 in OEIS A020755 is the first gap of length 13; the first gap of length 12 ends at 221,167,433. The record-gap discussion below is corrected accordingly (no differing-convention explanation is needed for that pair). This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


## Statement
Let A be sparse, |A cap [1,x]| = o(sqrt(x)), and B the integers divisible
by no member of A. Does x^{-1} sum_{b_i<x} (b_{i+1}-b_i)^2 have a finite
limit? For A = {p^2 : p prime}, B is the squarefree numbers.

## Result (finite partial advance only)
Exact census of squarefree gaps to N = 10^10 (`census.csv`): count,
S(N) = sum of squared gaps ending at or before N, ratio S(N)/N, maximum
gap and its location, at each decade. Headline:
- N=10^9: count 607,927,124; S=2,040,711,425; S/N=2.040711425; max gap 12 after 221,167,421.
- N=10^10: count 6,079,270,942; S=20,407,099,023; S/N=2.0407099023; max gap still 12.

Note on definition: S(N) sums gaps *ending* <= N; the problem's sum over
b_i < x differs by at most one gap term (<= 144 here), immaterial to the
ratio at the stated precision. This is **not** a solution of #489 and not
prize-eligible; existence of the limit for squarefree B is classical
(gap moments, e.g. Chan 2023, gamma<3.75), and the census is empirical
finite data consistent with a limit near 2.04071.

## Prior work declared
- Formal Conjectures / Lean claims and 2026 notes on #489 located in
  searches; a Dec-2026 review found a gap in one finite-limit argument.
  Not re-proved here.
- Searches on 2026-12-25 located no Erdős Problem a Day submission and
  no December-2026 Zenodo claim for #489 (dated-search statement).
  Strict "untouched" does not hold.
- OEIS checked before computing (2026-12-25): A005117 squarefree numbers
  (b-file n<=60794), A076259 gaps (b-file n<=10000), A020753/A020755
  record gaps (47,255,689,927 in OEIS A020755 is the first gap of length 13; the first gap of length 12 ends at 221,167,433, i.e. our max gap 12 after 221,167,421; no record claim is made). Exact-value search for S(10^9)/S(10^10) located no
  OEIS tabulation of the squared-gap sum.

## Method
Segmented sieve (`census489.c`, `nice -n 10`): periodic pattern modulo
44100 = 2^2*3^2*5^2*7^2 plus marking multiples of p^2 for p>=11.

## Verification
`python3 verify.py` — independent Python sieve to 10^7 recomputes count,
S, max gap and compares with census.csv; negative control (perturbed
S value) must fail. `python3 alt_verify.py` — mobius-style check via
square-divisor marking in a different formulation to 10^6.
