# Dynamic Range Sum Queries (1D Fenwick Tree)

You are given an array $A$ of $N$ integers (initially all $0$).

Process $Q$ queries of two types:

1. `1 i x`: Add $x$ to $A[i]$ ($1$-based index).
2. `2 l r`: Compute the sum of elements in the range $A[l \dots r]$: $\sum_{k=l}^r A[k]$.

### Input Format

- The first line contains two integers $N$ and $Q$.
- The next $Q$ lines describe the queries: `1 i x` or `2 l r`.

### Output Format

- For each query of type `2`, print the sum on a new line.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $1 \le i \le N$, $-10^9 \le x \le 10^9$
- $1 \le l \le r \le N$

---

### Example

#### Input

```text
5 6
1 1 5
1 3 2
1 5 7
2 1 3
1 2 4
2 1 4
```

#### Output

```text
7
11
```
