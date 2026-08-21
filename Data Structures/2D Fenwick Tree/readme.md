# 2D Range Update and Range Sum (2D Fenwick Tree)

You are given a 2D grid of size $N \times M$, initially filled with zeros.

Process $Q$ queries of two types:

1. `1 x1 y1 x2 y2 v`: Add integer $v$ to every cell in the subgrid $[x_1 \dots x_2] \times [y_1 \dots y_2]$.
2. `2 x1 y1 x2 y2`: Compute the sum of all elements in the subgrid $[x_1 \dots x_2] \times [y_1 \dots y_2]$.

### Input Format

- The first line contains three integers $N, M, Q$ (grid dimensions and number of queries).
- The next $Q$ lines describe the queries:
  - `1 x1 y1 x2 y2 v`
  - `2 x1 y1 x2 y2`

### Output Format

- For each query of type `2`, print the subgrid sum on a new line.

### Constraints

- $1 \le N, M \le 1000$
- $1 \le Q \le 10^5$
- $1 \le x_1 \le x_2 \le N$
- $1 \le y_1 \le y_2 \le M$
- $-10^5 \le v \le 10^5$

---

### Example

#### Input

```text
3 3 4
1 1 1 2 2 3
2 1 1 2 2
1 2 2 3 3 2
2 1 1 3 3
```

#### Output

```text
12
20
```
