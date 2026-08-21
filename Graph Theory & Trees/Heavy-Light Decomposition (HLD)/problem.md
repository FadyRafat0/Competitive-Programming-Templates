# Path Maximum Queries (Heavy-Light Decomposition)

You are given a tree with $N$ vertices numbered from $1$ to $N$. Each vertex $u$ has an initial integer value $V_u$.

Process $Q$ queries of two types:

1. `1 u x`: Update the value of vertex $u$ to $x$.
2. `2 u v`: Find the maximum value among all vertices on the simple path between vertex $u$ and vertex $v$.

### Input Format

- The first line contains two integers $N$ and $Q$ (the number of vertices and the number of queries).
- The second line contains $N$ space-separated integers $V_1, V_2, \dots, V_N$.
- The next $N - 1$ lines each contain two integers $u$ and $v$, representing an undirected edge between vertex $u$ and vertex $v$.
- The next $Q$ lines describe the queries: `1 u x` or `2 u v`.

### Output Format

- For each query of type `2`, print the maximum value on the path on a new line.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $1 \le u, v \le N$
- $-10^9 \le V_u, x \le 10^9$

---

### Example

#### Input

```text
5 5
1 2 3 4 5
1 2
1 3
2 4
2 5
2 4 5
1 2 10
2 4 5
2 3 4
2 1 1
```

#### Output

```text
5
10
10
1
```
