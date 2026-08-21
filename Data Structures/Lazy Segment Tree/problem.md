# Range Add and Range Sum Queries (Lazy Segment Tree)

You are given an array $A$ of $N$ integers (0-indexed).

Process $Q$ queries of two types:

1. `1 l r v`: Add integer $v$ to every element in the range $A[l \dots r]$.
2. `2 l r`: Compute the sum of elements in the range $A[l \dots r]$: $\sum_{i=l}^r A[i]$.

### Input Format

- The first line contains two integers $N$ and $Q$ (array size and number of queries).
- The second line contains $N$ space-separated integers $A_0, A_1, \dots, A_{N-1}$.
- The next $Q$ lines describe the queries: `1 l r v` or `2 l r`.

### Output Format

- For each query of type `2`, print the sum on a new line.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $0 \le l \le r < N$
- $-10^9 \le A_i, v \le 10^9$

---

### Example

#### Input

```text
5 5
1 2 3 4 5
2 0 4
1 1 3 10
2 0 4
2 1 2
2 3 4
```

#### Output

```text
15
45
25
19
```
