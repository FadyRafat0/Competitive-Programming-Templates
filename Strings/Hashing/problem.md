# Substring Palindrome Queries (Polynomial Rolling Hash)

You are given a string $S$ of length $N$ consisting of lowercase English letters.

Answer $Q$ queries. For each query, you are given two 1-based integers $l$ and $r$ ($1 \le l \le r \le N$). Determine whether the substring $S[l \dots r]$ is a palindrome.

### Input Format

- The first line contains two integers $N$ and $Q$.
- The second line contains the string $S$ of length $N$.
- The next $Q$ lines each contain two integers $l$ and $r$.

### Output Format

- For each query, print `YES` if the substring $S[l \dots r]$ is a palindrome, or `NO` otherwise on a new line.

### Constraints

- $1 \le N, Q \le 2 \cdot 10^5$
- $1 \le l \le r \le N$
- $S$ consists of lowercase English letters (`'a'`–`'z'`).

---

### Example

#### Input

```text
7 4
racecar
1 7
1 4
3 5
4 4
```

#### Output

```text
YES
NO
YES
YES
```
