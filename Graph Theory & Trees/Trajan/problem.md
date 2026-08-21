# Bridges, Articulation Points & Bridge Tree (Tarjan's Algorithm)

You are given an undirected graph with $N$ vertices (**1-based**: $1 \dots N$) and $M$ undirected edges. Multiple edges between the same pair of vertices are allowed.

Find:

1. All **Bridges** (cut edges).
2. All **Articulation Points** (cut vertices).
3. The **2-Edge-Connected Components (2-ECC)** and the condensed **Bridge-Block Tree**.

### Indexing Summary

- **Vertices**: `1-based` ($1 \dots N$)
- **2-ECC Component IDs (`id[u]`)**: `1-based` ($1 \dots \text{cur\_id}$)
- **Component Vertex Lists (`comp[id]`)**: `1-based` ($1 \dots \text{cur\_id}$)
- **Bridge Tree Adjacency (`bridge_adj`)**: `1-based` ($1 \dots \text{cur\_id}$)

### Input Format

- The first line contains two integers $N$ and $M$ (number of vertices and edges).
- The next $M$ lines each contain two integers $u$ and $v$, representing an undirected edge between vertex $u$ and vertex $v$.

### Output Format

- On the first line, print the number of bridges, followed by each bridge $(u, v)$ on a new line.
- On the next line, print the number of articulation points, followed by the space-separated list of cut vertices.
- On the next line, print the number of 2-ECC components.

### Constraints

- $1 \le N \le 2 \cdot 10^5$
- $0 \le M \le 2 \cdot 10^5$
- $1 \le u, v \le N$

---

### Example

#### Input

```text
6 6
1 2
2 3
1 3
3 4
4 5
5 6
```

#### Output

```text
3
5 6
4 5
3 4
3
3 4 5
4
```
