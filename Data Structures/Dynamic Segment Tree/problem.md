# Large Coordinate Range Sum Queries (Dynamic Segment Tree)

You maintain an array $A$ of size $10^9$ indexed from $1$ to $10^9$, where all elements are initially $0$.

Process $Q$ queries of two types:

1. `1 x v`: Add $v$ to $A[x]$ ($1 \le x \le 10^9$).
2. `2 l r`: Compute the sum of elements in the range $A[l \dots r]$: $\sum_{i=l}^r A[i]$.

### Input Format

- The first line contains an integer $Q$ (the number of queries).
- The next $Q$ lines describe the queries: `1 x v` or `2 l r`.

### Output Format

- For each query of type `2`, print the sum on a new line.

### Constraints

- $1 \le Q \le 2 \cdot 10^5$
- $1 \le x \le 10^9$
- $1 \le l \le r \le 10^9$
- $-10^4 \le v \le 10^4$

---

### Example

#### Input

```text
6
1 5 10
1 1000000000 20
2 1 10
2 1 1000000000
1 5 -3
2 1 10
```

#### Output

```text
10
30
7
```
