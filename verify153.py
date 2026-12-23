#!/usr/bin/env python3
"""Independent verifier for Erdős #153 finite exact values claimed in README.md.
Checks Sidon property, S(A), diameter cutoff arithmetic, and minimizer sets.
Does not rerun the branch-and-bound search (see bb_fast.cpp / logs)."""
from fractions import Fraction

def S(A):
    sums = sorted(A[i] + A[j] for i in range(len(A)) for j in range(i, len(A)))
    assert len(set(sums)) == len(sums), "sum collisions: not Sidon"
    return sum((sums[i+1] - sums[i])**2 for i in range(len(sums)-1))

def sidon(A):
    d = [A[j] - A[i] for i in range(len(A)) for j in range(i+1, len(A))]
    return len(set(d)) == len(d)

def balanced(m, total):
    q, r = divmod(total, m)
    return (m - r) * q * q + r * (q + 1) ** 2

def dcut(n, U):
    m = n * (n + 1) // 2 - 1
    D = 0
    while balanced(m, 2 * (D + 1)) <= U:
        D += 1
    return D

CASES = {
    10: (376, [0, 1, 9, 14, 24, 35, 41, 53, 57, 60]),
    11: (476, [0, 3, 7, 21, 23, 33, 48, 57, 65, 70, 76]),
    12: (642, [0, 2, 6, 11, 27, 42, 50, 64, 76, 83, 93, 96]),
    13: (794, [0, 2, 9, 12, 32, 47, 48, 72, 76, 90, 98, 103, 109]),
}

if __name__ == "__main__":
    for n, (U, A) in CASES.items():
        assert len(A) == n and A[0] == 0 and A == sorted(A)
        assert sidon(A), f"n={n} not Sidon"
        s = S(A)
        assert s == U, f"n={n} S={s} != {U}"
        t = n * (n + 1) // 2
        print(f"n={n} S={s} f<={Fraction(s, t)} D={A[-1]} Dcut(S)={dcut(n, U)} A={A}")
    # negative control: midpoint duplicate difference must be rejected
    bad = [0, 1, 7, 17, 29, 37, 41, 50, 52, 55]
    assert not sidon(bad)
    print("negative control OK; all checks passed")
