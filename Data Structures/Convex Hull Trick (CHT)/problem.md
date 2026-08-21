# Dynamic Line Add Get Max (Convex Hull Trick)

You maintain a dynamic collection of linear functions of the form $f(x) = m \cdot x + c$, which is initially empty.

Process $Q$ queries of two types:

1. `1 m c`: Add a new line $f(x) = m \cdot x + c$ to the collection.
2. `2 x`: Query the maximum value of $f(x)$ among all lines currently in the collection.

### Input Format

- The first line contains an integer $Q$ (the number of queries).
- The next $Q$ lines describe the queries:
  - `1 m c`: Add line $y = m \cdot x + c$.
  - `2 x`: Query maximum value at $x$ (it is guaranteed that at least one line exists prior to any type 2 query).

### Output Format

- For each query of type `2`, print the maximum value of $m \cdot x + c$ on a new line.

### Constraints

- $1 \le Q \le 2 \cdot 10^5$
- $-10^9 \le m, c, x \le 10^9$

---

### Example

#### Input

```text
6
1 2 0
1 -1 3
2 1
2 3
1 3 -2
2 2
```

#### Output

```text
2
6
4
```
