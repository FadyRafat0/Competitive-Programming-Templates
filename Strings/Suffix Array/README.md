# Suffix Array & LCP Array Construction

You are given a string $S$ of length $N$ consisting of lowercase English letters.

Compute:

1. The **Suffix Array** $P$: the 0-based starting indices of all non-empty suffixes of $S$, sorted in lexicographical order.
2. The **LCP Array** (Longest Common Prefix): the lengths of the longest common prefixes between consecutive sorted non-empty suffixes.

### Indexing Summary

- **Input String $S$**: `0-based` ($0 \dots N - 1$)
- **Internal Terminal Suffix**: Appends `\0` (index $N$) as the smallest suffix at `p[0]`.
- **Non-Empty Suffixes ($P$)**: `p[1 \dots N]` contains the 0-based starting positions of the sorted suffixes.
- **LCP Array**: `lcp[i]` stores the LCP length between suffix `p[i]` and suffix `p[i - 1]`.

### Input Format

- A single line containing the string $S$.

### Output Format

- On the first line, print $N$ space-separated integers: the Suffix Array `p[1 ... N]`.
- On the second line, print $N - 1$ space-separated integers: the LCP Array between adjacent non-empty suffixes `lcp[2 ... N]`.

### Constraints

- $1 \le N \le 2 \cdot 10^5$
- $S$ consists solely of lowercase English letters (`'a'`–`'z'`).

---

### Example

#### Input

```text
ababba
```

#### Output

```text
5 0 2 4 1 3
1 2 0 2 1
```
