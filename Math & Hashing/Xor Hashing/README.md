# Subarray Even Frequency Queries (Random XOR Hashing)

You are given an array $A$ of $N$ integers ($1$-indexed: $1 \dots N$). A subarray $A[l \dots r]$ is called **balanced** if every distinct integer present in the subarray appears an **even** number of times.

Process $Q$ queries. In each query, you are given two indices $l$ and $r$ ($1 \le l \le r \le N$). Determine whether the subarray $A[l \dots r]$ is balanced.

### Indexing Summary

- **Array & Query Ranges $[l, r]$**: `1-based` ($1 \le l \le r \le N$)
- **Value Space ($val[]$)**: `1-based` ($1 \dots \text{MAX\_VAL}$)
- **Prefix XOR Array ($pref[]$)**: `1-based` ($0 \dots N$ with $pref[0] = 0$)

### Input Format

- The first line contains two integers $N$ and $Q$ (array size and number of queries).
- The second line contains $N$ space-separated integers $A_1, A_2, \dots, A_N$.
- The next $Q$ lines each contain two integers $l$ and $r$.

### Output Format

- For each query, print `YES` if all elements in the subarray appear an even number of times, or `NO` otherwise.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $1 \le A_i \le 10^6$
- $1 \le l \le r \le N$

---

### Example

#### Input

```text
6 4
2 3 2 3 5 5
1 4
1 3
5 6
2 5
```

#### Output

```text
YES
NO
YES
NO
```
