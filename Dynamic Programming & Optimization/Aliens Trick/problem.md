# Maximum Sum with at most K Subarrays (Aliens Trick)

You are given an array $A$ of $N$ integers and an integer $K$. You need to choose at most $K$ non-overlapping contiguous subarrays such that the sum of all elements in the chosen subarrays is maximized.

An empty selection is valid and gives a sum of $0$.

### Input Format

- First line contains two integers $N$ and $K$.
- Second line contains $N$ space-separated integers $A_1, A_2, \dots, A_N$.

### Output Format

- Print a single integer: the maximum possible total sum choosing at most $K$ disjoint subarrays.

### Constraints

- $1 \le K \le N \le 2 \cdot 10^5$
- $-10^9 \le A_i \le 10^9$

---

### Example

#### Input

```text
6 2
2 -1 3 -4 5 -2
```

#### Output

```text
9
```
