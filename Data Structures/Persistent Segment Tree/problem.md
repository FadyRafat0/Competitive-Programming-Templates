# Versioned Range Sum Queries (Persistent Segment Tree with Build)

You maintain an array of size $N$, initially filled with zeros at **version $0$**.

Process $Q$ queries of two types:

1. `1 k i x`: Create a new version by copying version $k$ and adding $x$ to index $i$ ($1$-based index). The new version is assigned the next version number ($1, 2, \dots$).
2. `2 k l r`: Compute the sum of elements in the range $[l, r]$ at version $k$: $\sum_{j=l}^r A_k[j]$.

### Indexing Summary

- **Array & Query Ranges $[l, r]$**: `1-based` ($1 \dots N$)
- **Versions**: `0-based` ($0$-th version created at start via `build(1, N)`)

### Input Format

- The first line contains two integers $N$ and $Q$ (array size and number of queries).
- The next $Q$ lines describe the queries:
  - `1 k i x`: Update index $i$ of version $k$ by adding $x$.
  - `2 k l r`: Range sum in $[l, r]$ at version $k$.

### Output Format

- For each query of type `2`, print the sum on a new line.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $1 \le i \le N$, $1 \le l \le r \le N$
- $-10^9 \le x \le 10^9$
- $0 \le k < \text{current number of versions}$

---

### Example

#### Input

```text
5 6
1 0 2 5
1 1 4 3
2 1 1 5
2 2 1 5
1 1 2 -2
2 3 1 3
```

#### Output

```text
5
8
3
```
