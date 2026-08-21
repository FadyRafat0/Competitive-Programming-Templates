# Minimum Sum of Squared Subarrays (Divide and Conquer DP)

You are given an array $A$ of $N$ positive integers and an integer $M$.

You need to partition the array into exactly $M$ non-empty contiguous subarrays such that the sum of the squares of the subarray sums is minimized.

Formally, choose indices $0 = i_0 < i_1 < i_2 < \dots < i_M = N$ to minimize:
$$\sum_{k=1}^{M} \left( \sum_{j = i_{k-1} + 1}^{i_k} A_j \right)^2$$

### Input Format

- The first line contains two integers $N$ and $M$ (the number of elements and the number of subarrays).
- The second line contains $N$ space-separated integers $A_1, A_2, \dots, A_N$.

### Output Format

- Print a single integer: the minimum possible sum of squares across all $M$ subarrays.

### Constraints

- $1 \le M \le N \le 3000$
- $1 \le A_i \le 10^5$

---

### Example

#### Input

```text
5 3
1 2 3 4 5
```

#### Output

```text
77
```
