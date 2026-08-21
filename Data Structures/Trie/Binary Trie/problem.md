# Dynamic XOR Queries (Binary Trie)

You are given a multiset of integers $S$. Initially, $S = \{0\}$.

Process $Q$ queries of the following three types:

1. `+ x`: Insert integer $x$ into $S$.
2. `- x`: Remove one instance of integer $x$ from $S$ (it is guaranteed that $x$ exists in $S$).
3. `? x`: Find the maximum value of $x \oplus v$ among all elements $v \in S$.

### Input Format

- The first line contains an integer $Q$ (the number of queries).
- The next $Q$ lines each contain a query: `+ x`, `- x`, or `? x`.

### Output Format

- For each query of type `?`, print the maximum XOR value on a new line.

### Constraints

- $1 \le Q \le 2 \cdot 10^5$
- $1 \le x \le 10^9$

---

### Example

#### Input

```text
8
+ 8
+ 9
+ 11
+ 6
+ 1
? 3
- 8
? 3
```

#### Output

```text
11
10
```
