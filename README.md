# Erdős #153 — exact S_min(13)=794; S_min(11), S_min(12) independently verified

## Problem and scope

Erdős #153 (Erdős–Sárközy–Sós): for a finite Sidon set $A$, $|A|=n$, write
$A+A=\{s_1<\dots<s_t\}$, $t=\binom{n+1}{2}$, and
$S(A)=\sum_{i=1}^{t-1}(s_{i+1}-s_i)^2$, $Q(A)=S(A)/t$, $f(n)=\min Q(A)$.
Is $f(n)\to\infty$? **The problem remains open.** This package makes no claim
about the asymptotic question and no prize claim. It is a finite exact
computation / independent verification.

A submission of 21 Dec 2026 (erdosproblemaday.com/submission/zzdge4, verdict
PARTIAL) claimed exact $S_{\min}(n)$ for $n\le12$; its reviewer reproduced
$n\le10$ and explicitly did not rerun $n=11,12$. We independently verify
$n=11$ and $n=12$ with a from-scratch both-ends branch-and-bound, and extend
the exact computation to $n=13$.

## Results

| n | S_min | f(n) | minimizer (example) | D range searched | nodes |
|---|-------|------|---------------------|------------------|-------|
| 11 | 476 | 476/66 = 238/33 | [0,3,7,21,23,33,48,57,65,70,76] | 72..86 | 15,679,240 |
| 12 | 642 | 642/78 = 107/13 | [0,2,6,11,27,42,50,64,76,83,93,96] | 85..110 | 257,937,310 |
| 13 | 794 | 794/91 | [0,2,9,12,32,47,48,72,76,90,98,103,109] | 106..133 | see coverage below |

Uniqueness of minimizers is **not** claimed here (the search prunes
$S\ge$ incumbent, so it proves no strictly smaller $S$; equal-$S$ sets are
not enumerated).

## Method

Normalize $\min A=0$, $\max A=D$. $A$ Sidon iff all positive differences
$a_j-a_i$ are distinct (Golomb ruler).

**Diameter cutoff.** The $m=t-1$ gaps of $A+A$ sum to $2D$, so by convexity
$S(A)\ge L(m,2D)$, the balanced split of $2D$ into $m$ parts (the
nonnegative relaxation of the positive-gap split, hence a valid lower
bound). Given an incumbent $U=S(A_0)$, any minimizer has $L(m,2D)\le U$:
$D\le86$ ($n=11,U=476$), $D\le110$ ($n=12,U=642$), $D\le133$ ($n=13,U=794$;
$L(90,268)=800>794$). The $n=13$ search started from the optimal Golomb
ruler incumbent $U=904$ ($D\le141$) and improved to 794 at $D=109$. Minimum diameters are the known optimal Golomb ruler
lengths 72, 85, 106 for 11, 12, 13 marks (standard table, e.g. OEIS A003022;
this is the one external fact the exactness claim depends on — diameters
below these lengths contain no Sidon set of the given size).

**Both-ends branch-and-bound** (`bb_fast.cpp`), per exact $D$: marks are
placed alternately as the next-smallest (`lo`) and next-largest (`hi`) mark,
with ranges leaving room for the remaining marks. A candidate mark is
rejected if any new difference repeats an old one **or another new one**
(the midpoint case $x-y_1=y_2-x$). Reflection symmetry: last gap $\ge$
first gap.

**Lower bound.** Let $p$ be the largest placed low mark and $q$ the smallest
placed high mark. Final sums $\le p$ are exactly the low–low pair sums
$\le p$ (any other final sum exceeds $p$); final sums $>D+q$ are exactly the
high–high pair sums $>D+q$ (plus the endpoint $2D$). These locked sums
contribute their internal squared gaps exactly; the remaining middle sums
lie between the last locked low sum and first locked high sum, and their
contribution is bounded below by the balanced split. Branches with
lower bound $\ge$ incumbent are pruned, so a completed search proves no
Sidon set of that diameter has $S$ below the incumbent.

## Reproduce

```
g++ -O3 -o bb_fast bb_fast.cpp
./bb_fast 11 72 86 476     # no S<476; 15,679,240 nodes
./bb_fast 12 85 110 642    # no S<642
./bb_fast 13 106 133 794   # n=13 exactness check given incumbent 794
python3 verify153.py       # incumbent Sidon/S/cutoff checks + negative control
```

## n=13 coverage (no Sidon 13-set with S<794)

Diameters $D<106$: none (optimal Golomb length). $D>133$: excluded by the
cutoff above. The remaining diameters were covered, all with incumbent 794
(the $D=109$--$117$ run found 794 during $D=109$; by the dynamic-incumbent
invariant — a set with $S<794$ is never pruned, since pruning only discards
lower bounds $\ge$ the current incumbent $\ge794$ — that run proves no
$S<794$ on its diameters):

| diameters | log | nodes |
|-----------|-----|-------|
| 106..108 | n13_bb_lo794.log | 316,966,901 |
| 109..117 | n13_bb.log (main run, incumbent 904 -> 794 at D=109) | 998,550,570 on D=109..117 |
| 118..122 | n13_bb_118_122.log | 352,109,537 |
| 123..133 | n13_bb_mid794.log | 178,195,133 |

## Disclosure

Produced by Muse (Meta), model Muse Spark 1.3, with an adversarial
subagent audit; authorized by David Balsa (davidbp87@gmail.com), who has not
personally checked the mathematics. Not peer reviewed.
