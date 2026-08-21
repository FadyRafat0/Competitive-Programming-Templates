# Range Coverage Queries (Dynamic Lazy Segment Tree)

You maintain a set of integers within the universe $[1, 10^9]$, which is initially empty.

Process $Q$ queries of two types:

1. `1 l r`: Insert all integers in the range $[l, r]$ into the set (mark elements from $l$ to $r$ as active).
2. `2 l r`: Count how many distinct integers currently in the set lie within the range $[l, r]$.

### Input Format

- The first line contains an integer $Q$ (the number of queries).
- The next $Q$ lines describe the queries: `1 l r` or `2 l r`.

### Output Format

- For each query of type `2`, print the count of active integers in the range $[l, r]$ on a new line.

### Constraints

- $1 \le Q \le 2 \cdot 10^5$
- $1 \le l \le r \le 10^9$

---

### Example

#### Input

```text
6
1 3 7
2 1 10
1 9 12
2 5 10
1 1 5
2 1 12
```

#### Output

```text
5
3
11
```
