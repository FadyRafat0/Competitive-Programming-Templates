# Distinct Subset Sums (Bitset Optimization)

You are given an array $A$ of $N$ positive integers.

Find all distinct positive integers that can be formed as the sum of a non-empty subset of $A$.

### Input Format

- The first line contains an integer $N$.
- The second line contains $N$ space-separated integers $A_1, A_2, \dots, A_N$.

### Output Format

- On the first line, print the total number of distinct positive subset sums.
- On the second line, print all distinct positive subset sums in ascending order, separated by spaces.

### Constraints

- $1 \le N \le 10^3$
- $1 \le A_i \le 100$
- The maximum possible subset sum will not exceed $10^5$.

---

### Example

#### Input

```text
4
1 3 3 5
```

#### Output

```text
8
1 3 4 5 6 7 9 12
```
