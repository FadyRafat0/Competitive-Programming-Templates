# Connected Components in Edge Subranges (Rollback Mo's + DSU)

You are given an undirected graph with $N$ vertices (**1-based**: $1, 2, \dots, N$) and $M$ undirected edges (**0-based**: $0, 1, \dots, M - 1$).

Process $Q$ queries. In each query, you are given an edge index range $[l, r]$ (**0-based**: $0 \le l \le r < M$). Determine the number of connected components in the graph considering **only** the edges with indices $l, l+1, \dots, r$.

### Indexing Summary

- **Vertices**: `1-based` ($1 \dots N$)
- **Edge Indices**: `0-based` ($0 \dots M - 1$)
- **Query Ranges $[l, r]$**: `0-based` over edges
- **Query IDs**: `0-based` ($0 \dots Q - 1$)

### Input Format

- The first line contains three integers $N, M, Q$ (number of vertices, edges, and queries).
- The next $M$ lines describe the edges: the $i$-th line contains two integers $u$ and $v$ representing the $i$-th edge ($0$-indexed edge, connecting $1$-based vertices $u$ and $v$).
- The next $Q$ lines describe the queries: each contains two integers $l$ and $r$ ($0$-based edge range).

### Output Format

- For each query, print the number of connected components on a new line in the original query order.

### Constraints

- $1 \le N, M, Q \le 2 \cdot 10^5$
- $1 \le u, v \le N$
- $0 \le l \le r < M$

---

### Example

#### Input

```text
5 5 4
1 2
2 3
4 5
3 4
1 5
0 1
0 2
2 3
0 4
```

#### Output

```text
3
2
3
1
```
