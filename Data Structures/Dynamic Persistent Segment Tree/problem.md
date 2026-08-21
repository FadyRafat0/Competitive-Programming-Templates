# Range Value Frequency Queries (Persistent Segment Tree)

You are given an array $A$ of $N$ positive integers.

Answer $Q$ independent queries. In each query, you are given four integers $L, R, X, Y$. Determine how many elements in the subarray $A[L \dots R]$ have values in the range $[X, Y]$ (i.e., count the number of indices $i$ such that $L \le i \le R$ and $X \le A[i] \le Y$).

### Input Format

- The first line contains two integers $N$ and $Q$ (array size and number of queries).
- The second line contains $N$ space-separated integers $A_1, A_2, \dots, A_N$.
- The next $Q$ lines each contain four integers $L, R, X, Y$.

### Output Format

- For each query, print the count of elements satisfying the condition on a new line.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $1 \le A_i \le 10^9$
- $1 \le L \le R \le N$
- $1 \le X \le Y \le 10^9$

---

### Example

#### Input

```text
5 4
5 1 3 2 4
1 5 2 4
2 4 1 3
1 3 4 5
3 5 1 1
```

#### Output

```text
3
3
1
0
```
