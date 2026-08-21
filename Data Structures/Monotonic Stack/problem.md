# Nearest Greater & Smaller Elements (Monotonic Stack)

You are given an array $A$ of $N$ integers ($0$-indexed: $0 \dots N - 1$).

For each index $i$, find:

1. `nxtGreater`: Index of nearest element to the right strictly greater than $A[i]$ (or $N$ if none).
2. `prvGreater`: Index of nearest element to the left strictly greater than $A[i]$ (or $-1$ if none).
3. `nxtSmaller`: Index of nearest element to the right strictly smaller than $A[i]$ (or $N$ if none).
4. `prvSmaller`: Index of nearest element to the left strictly smaller than $A[i]$ (or $-1$ if none).

### Input Format

- The first line contains an integer $N$.
- The second line contains $N$ space-separated integers $A_0, A_1, \dots, A_{N-1}$.

### Output Format

- Print 4 lines, each containing $N$ space-separated integers:
  - Line 1: `nxtGreater`
  - Line 2: `prvGreater`
  - Line 3: `nxtSmaller`
  - Line 4: `prvSmaller`

### Constraints

- $1 \le N \le 2 \cdot 10^5$
- $-10^9 \le A_i \le 10^9$

---

### Example

#### Input

```text
5
3 1 4 1 5
```

#### Output

```text
2 2 4 4 5
-1 0 -1 2 -1
1 5 3 5 5
-1 -1 1 -1 3
```
