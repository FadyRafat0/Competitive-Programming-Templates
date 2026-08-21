# Minimum Cost Stone Merging (Knuth's DP Optimization)

There are $N$ piles of stones placed in a row with sizes $A_1, A_2, \dots, A_N$.

In each step, you can merge any two adjacent piles into a single pile. The cost of merging any contiguous range of piles from index $i$ to index $j$ is equal to the sum of stones in that range: $\sum_{k=i}^j A_k$.

Find the minimum total cost to merge all $N$ piles into a single pile.

### Input Format

- The first line contains an integer $N$ (the number of piles).
- The second line contains $N$ space-separated integers $A_1, A_2, \dots, A_N$.

### Output Format

- Print a single integer: the minimum total cost to merge all piles.

### Constraints

- $1 \le N \le 5000$
- $1 \le A_i \le 10^5$

---

### Example

#### Input

```text
4
1 2 3 4
```

#### Output

```text
19
```
