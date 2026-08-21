# Range Distinct Elements Queries (Mo's Algorithm)

You are given an array $A$ of $N$ integers and $Q$ range queries.

For each query $(l, r)$, determine the number of **distinct** values in the subarray $A[l \dots r]$ (0-indexed).

### Input Format

- The first line contains two integers $N$ and $Q$ (the size of the array and the number of queries).
- The second line contains $N$ space-separated integers $A_0, A_1, \dots, A_{N-1}$.
- The next $Q$ lines each contain two integers $l$ and $r$ ($0 \le l \le r < N$).

### Output Format

- For each query, print the number of distinct values on a new line in the order of the queries in the input.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $0 \le l \le r < N$
- $1 \le A_i \le 10^6$

---

### Example

#### Input

```text
5 3
1 1 2 1 3
0 1
1 3
0 4
```

#### Output

```text
1
2
3
```
