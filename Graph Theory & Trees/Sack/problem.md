# Distinct Colors in Subtrees (DSU on Tree / Sack)

You are given a rooted tree with $N$ vertices numbered from $1$ to $N$, rooted at vertex $1$. Each vertex $u$ has an associated color $C_u$.

For every vertex $u$ ($1 \le u \le N$), compute the number of distinct colors present in the subtree rooted at $u$.

### Indexing Summary

- **Vertices**: `1-based` ($1 \dots N$)
- **Root**: Vertex $1$
- **Queries / Answers**: `1-based` array $ans[1 \dots N]$

### Input Format

- The first line contains an integer $N$ (the number of vertices).
- The second line contains $N$ space-separated integers $C_1, C_2, \dots, C_N$ (the color of each vertex).
- The next $N - 1$ lines each contain two integers $u$ and $v$, representing an undirected edge between vertex $u$ and vertex $v$.

### Output Format

- Print $N$ space-separated integers, where the $u$-th integer is the number of distinct colors in the subtree rooted at vertex $u$.

### Constraints

- $1 \le N \le 2 \cdot 10^5$
- $1 \le C_u \le N$
- $1 \le u, v \le N$

---

### Example

#### Input

```text
5
1 2 2 3 1
1 2
1 3
2 4
2 5
```

#### Output

```text
3 2 1 1 1
```
