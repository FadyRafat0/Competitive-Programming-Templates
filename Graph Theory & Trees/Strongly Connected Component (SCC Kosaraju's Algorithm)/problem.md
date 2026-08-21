# Strongly Connected Components & Condensation DAG (Kosaraju's Algorithm)

You are given a directed graph with $N$ vertices (**1-based**: $1, 2, \dots, N$) and $M$ directed edges.

Find all **Strongly Connected Components (SCCs)** in the graph and construct the **Condensation DAG** (the graph where each SCC is contracted into a single component vertex).

### Indexing Summary

- **Vertices**: `1-based` ($1 \dots N$)
- **SCC Leader ID (`id[u]`)**: `1-based` representative vertex for the component containing vertex $u$
- **Condensation Graph (`scc[u]`)**: `1-based` adjacency list between component leaders

### Input Format

- The first line contains two integers $N$ and $M$ (number of vertices and directed edges).
- The next $M$ lines each contain two integers $u$ and $v$, representing a directed edge $u \to v$.

### Output Format

- On the first line, print $K$: the number of strongly connected components.
- On the second line, print $N$ space-separated integers, where the $i$-th integer is the component leader ID `id[i]` of vertex $i$.
- On the third line, print $E_{dag}$: the total number of unique directed edges in the condensation DAG.

### Constraints

- $1 \le N \le 5 \cdot 10^5$
- $0 \le M \le 5 \cdot 10^5$
- $1 \le u, v \le N$

---

### Example

#### Input

```text
5 5
1 2
2 3
3 1
3 4
4 5
```

#### Output

```text
3
3 3 3 4 5
2
```
