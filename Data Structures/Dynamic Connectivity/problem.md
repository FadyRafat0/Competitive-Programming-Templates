# Offline Dynamic Connectivity (Segment Tree over Time + Rollback DSU)

You are given an undirected graph with $N$ vertices (numbered $1$ to $N$) and initially no edges.

You will process $Q$ events sequentially over time:

- `+ u v`: Add an undirected edge between vertex $u$ and vertex $v$.
- `- u v`: Remove the existing edge between vertex $u$ and vertex $v$.

After each of the $Q$ events, output the current number of connected components in the graph.

### Input Format

- The first line contains two integers $N$ and $Q$.
- The next $Q$ lines describe the events in chronological order: `+ u v` or `- u v`.

### Output Format

- Print $Q$ lines. The $i$-th line should contain the number of connected components after the $i$-th event.

### Constraints

- $1 \le N, Q \le 3 \cdot 10^5$
- $1 \le u, v \le N$, $u \ne v$
- It is guaranteed that you will not add an edge that already exists, and you will not remove an edge that does not exist.

---

### Example

#### Input

```text
5 5
+ 1 2
+ 2 3
+ 4 5
- 1 2
- 2 3
```

#### Output

```text
4
3
2
2
4
```
