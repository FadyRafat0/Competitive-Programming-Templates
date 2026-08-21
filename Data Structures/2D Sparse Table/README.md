# 2D Subgrid Maximum Query (2D Sparse Table)

You are given a 2D matrix $G$ with $N$ rows and $M$ columns ($0$-indexed).

Process $Q$ static subgrid queries. In each query, you are given the top-left cell $(r_1, c_1)$ and bottom-right cell $(r_2, c_2)$ ($0 \le r_1 \le r_2 < N$, $0 \le c_1 \le c_2 < M$). Find the maximum value located within this subgrid.

### Indexing Summary

- **Grid Coordinates & Queries**: `0-based` ($0 \le r < N, 0 \le c < M$)
- **Bounding Box**: $[r_1, r_2] \times [c_1, c_2]$ inclusive

### Input Format

- The first line contains three integers $N, M, Q$ (number of rows, columns, and queries).
- The next $N$ lines each contain $M$ space-separated integers representing the matrix $G$.
- The next $Q$ lines each contain four integers $r_1, c_1, r_2, c_2$.

### Output Format

- For each query, print the maximum value in the subgrid on a new line.

### Constraints

- $1 \le N, M \le 1000$
- $1 \le N \times M \le 10^6$
- $1 \le Q \le 2 \cdot 10^5$
- $0 \le r_1 \le r_2 < N$
- $0 \le c_1 \le c_2 < M$
- $-10^9 \le G_{i, j} \le 10^9$

---

### Example

#### Input

```text
3 4 3
1 3 4 2
7 2 8 1
5 6 3 9
0 0 1 1
0 0 2 3
1 1 2 2
```

#### Output

```text
7
9
8
```
