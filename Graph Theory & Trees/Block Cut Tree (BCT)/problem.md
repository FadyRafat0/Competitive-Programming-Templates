# Biconnected Components and Articulation Points (Block-Cut Tree)

You are given an undirected graph with $N$ vertices and $M$ edges. The graph may be disconnected and may contain multiple connected components.

Decompose the graph using a **Block-Cut Tree** into:

1. All **Articulation Points** (cut vertices) whose removal increases the number of connected components.
2. All **Biconnected Components (BCCs)** (maximal 2-vertex-connected subgraphs / blocks).

### Input Format

- The first line contains two integers $N$ and $M$ (number of vertices and edges).
- The next $M$ lines each contain two integers $u$ and $v$ representing an undirected edge between vertices $u$ and $v$.

### Output Format

- On the first line, print the total number of articulation points $K$, followed by the $K$ 1-based vertex indices in ascending order.
- On the second line, print the total number of biconnected components $B$.
- On the next $B$ lines, print the size of each component followed by its constituent vertices in ascending order. Sort the components lexicographically by their first vertex.

### Constraints

- $1 \le N \le 10^5$
- $0 \le M \le 2 \cdot 10^5$
- $1 \le u, v \le N$, $u \ne v$

---

### Example

#### Input

```text
5 6
1 2
2 3
3 1
3 4
4 5
5 3
```

#### Output

```text
1 3
2
3 1 2 3
3 3 4 5
```
