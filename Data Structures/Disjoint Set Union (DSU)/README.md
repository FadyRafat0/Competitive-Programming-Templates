# Dynamic Connectivity Queries (Disjoint Set Union)

You are given an undirected graph with $N$ vertices (numbered $1$ to $N$) and initially no edges.

Process $Q$ queries of two types:

1. `1 u v`: Add an undirected edge between vertex $u$ and vertex $v$.
2. `2 u v`: Check if vertex $u$ and vertex $v$ belong to the same connected component.

### Input Format

- The first line contains two integers $N$ and $Q$.
- The next $Q$ lines each contain three integers representing a query: `1 u v` or `2 u v`.

### Output Format

- For each query of type `2`, print `YES` if $u$ and $v$ are in the same component, or `NO` otherwise on a new line.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $1 \le u, v \le N$

---

### Example

#### Input

```text
5 6
1 1 2
1 2 3
2 1 3
2 1 4
1 4 5
2 4 5
```

#### Output

```text
YES
NO
YES
```
