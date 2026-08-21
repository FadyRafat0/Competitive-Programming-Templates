# Point Update Range Sum Queries (Sqrt Decomposition)

You are given an array $A$ of $N$ integers ($0$-indexed: $0 \dots N - 1$).

Process $Q$ queries of two types:

1. `1 i x`: Update the value at index $i$ to $x$ ($A[i] = x$).
2. `2 l r`: Compute the sum of elements in the range $A[l \dots r]$: $\sum_{j=l}^r A[j]$.

### Indexing Summary

- **Array & Query Ranges $[l, r]$**: `0-based` ($0 \le l \le r < N$)
- **Update Index $i$**: `0-based` ($0 \le i < N$)
- **Block ID**: `0-based` ($0 \dots \lfloor (N - 1) / \text{SQ} \rfloor$)

### Input Format

- The first line contains two integers $N$ and $Q$ (array size and number of queries).
- The second line contains $N$ space-separated integers $A_0, A_1, \dots, A_{N-1}$.
- The next $Q$ lines describe the queries:
  - `1 i x`
  - `2 l r`

### Output Format

- For each query of type `2`, print the sum on a new line.

### Constraints

- $1 \le N, Q \le 10^5$
- $0 \le i < N$
- $0 \le l \le r < N$
- $-10^9 \le A_i, x \le 10^9$

---

### Example

#### Input

```text
5 5
1 2 3 4 5
2 0 4
1 2 10
2 0 4
2 1 3
2 4 4
```

#### Output

```text
15
22
16
5
```
