# Palindromic Substrings & Range Queries (Manacher's Algorithm)

You are given a string $S$ consisting of $N$ lowercase English letters, followed by $Q$ queries.

First, determine the **longest palindromic substring** in $S$ (if there are multiple of the same maximum length, output any).

Then, answer $Q$ queries. Each query consists of two 0-based indices $l$ and $r$ ($0 \le l \le r < N$). For each query, determine whether the substring $S[l \dots r]$ is a palindrome.

### Input Format

- The first line contains the string $S$ and an integer $Q$ (the number of queries).
- The next $Q$ lines each contain two 0-based integers $l$ and $r$.

### Output Format

- On the first line, print the longest palindromic substring in $S$.
- On the next $Q$ lines, print `YES` if the substring $S[l \dots r]$ is a palindrome, or `NO` otherwise.

### Constraints

- $1 \le |S| \le 10^6$
- $1 \le Q \le 2 \cdot 10^5$
- $0 \le l \le r < |S|$
- $S$ consists solely of lowercase English letters (`'a'`–`'z'`).

---

### Example

#### Input

```text
abbabba 3
0 6
1 5
1 4
```

#### Output

```text
abbabba
YES
YES
NO
```
