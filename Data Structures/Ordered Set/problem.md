# Dynamic Order Statistics Queries (PBDS Ordered Set)

You maintain a dynamic set of unique integers, which is initially empty.

Process $Q$ queries of four types:

1. `1 x`: Insert $x$ into the set (if not already present).
2. `2 x`: Erase $x$ from the set (if present).
3. `3 k`: Find the $k$-th smallest element in the set (**0-based** index).
4. `4 x`: Count the number of elements in the set strictly smaller than $x$ (`order_of_key`).

### Indexing Summary

- **Set Elements**: Unique integers.
- **`k`-th Smallest Index**: `0-based` ($0 \dots \text{size} - 1$).
- **`order_of_key(x)`**: Returns the count of elements strictly smaller than $x$.

### Input Format

- The first line contains an integer $Q$ (the number of queries).
- The next $Q$ lines describe the queries:
  - `1 x`
  - `2 x`
  - `3 k`
  - `4 x`

### Output Format

- For each query of type `3` and `4`, print the answer on a new line.

### Constraints

- $1 \le Q \le 2 \cdot 10^5$
- $-10^9 \le x \le 10^9$
- For type `3` queries: $0 \le k < \text{current size of the set}$.

---

### Example

#### Input

```text
8
1 10
1 20
1 15
3 0
3 1
4 15
2 10
3 0
```

#### Output

```text
10
15
1
15
```
