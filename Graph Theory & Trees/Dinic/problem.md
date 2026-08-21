# Maximum Network Flow (Dinic's Algorithm)

You are given a directed network consisting of $N$ vertices (numbered $1$ through $N$) and $M$ directed edges with capacities.

Find the maximum flow from the source vertex $S$ to the sink vertex $T$.

### Input Format

- The first line contains four integers $N, M, S, T$ (number of vertices, number of edges, source vertex, and sink vertex).
- The next $M$ lines each contain three integers $u, v, c$ representing a directed edge from $u$ to $v$ with capacity $c$.

### Output Format

- Print a single integer: the maximum flow from $S$ to $T$.

### Constraints

- $2 \le N \le 5000$
- $1 \le M \le 3 \cdot 10^4$
- $1 \le S, T \le N$, $S \ne T$
- $1 \le u, v \le N$
- $0 \le c \le 10^9$

---

### Example

#### Input

```text
4 5 1 4
1 2 3
1 3 2
2 3 1
2 4 2
3 4 3
```

#### Output

```text
5
```
