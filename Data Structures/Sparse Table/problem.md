# Range Minimum Query (1D Sparse Table)

You are given an array $A$ of $N$ integers ($0$-indexed: $0 \dots N - 1$).

Process $Q$ static range queries. In each query, you are given two indices $l$ and $r$ ($0 \le l \le r < N$). Find the minimum value in the subarray $A[l \dots r]$.

### Indexing Summary

- **Array & Query Ranges $[l, r]$**: `0-based` ($0 \le l \le r < N$)

### Input Format

- The first line contains two integers $N$ and $Q$ (array size and number of queries).
- The second line contains $N$ space-separated integers $A_0, A_1, \dots, A_{N-1}$.
- The next $Q$ lines each contain two integers $l$ and $r$.

### Output Format

- For each query, print the minimum value in the specified range on a new line.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $0 \le l \le r < N$
- $-10^9 \le A_i \le 10^9$

---

### Example

#### Input

```text
5 4
4 2 5 1 3
0 4
1 2
2 4
3 3
```

#### Output

```text
1
2
1
1
```
