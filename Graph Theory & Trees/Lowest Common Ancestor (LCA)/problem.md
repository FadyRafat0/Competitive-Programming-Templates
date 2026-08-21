# Lowest Common Ancestor Queries (Binary Lifting)

You are given a rooted tree with $N$ vertices numbered from $1$ to $N$, with the root at vertex $1$.

Process $Q$ queries. In each query, you are given two vertices $u$ and $v$. Find the **Lowest Common Ancestor (LCA)** of $u$ and $v$.

### Input Format

- The first line contains two integers $N$ and $Q$ (the number of vertices and queries).
- The next $N - 1$ lines each contain two integers $u$ and $v$, representing an undirected edge between vertex $u$ and vertex $v$.
- The next $Q$ lines each contain two integers $u$ and $v$.

### Output Format

- For each query, print the LCA of $u$ and $v$ on a new line.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $1 \le u, v \le N$

---

### Example

#### Input

```text
6 4
1 2
1 3
2 4
2 5
3 6
4 5
4 6
2 3
1 4
```

#### Output

```text
2
1
1
1
```
