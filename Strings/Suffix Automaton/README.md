# Substring Occurrence & Frequency Queries (Suffix Automaton)

You are given a string $S$ consisting of $N$ lowercase English letters, followed by $Q$ queries.

Process $Q$ queries of the following types:

1. `1 T`: Check if string $T$ appears as a substring in $S$ (`YES` / `NO`).
2. `2 T`: Find the total number of occurrences of string $T$ in $S$.
3. `3`: Print the total number of distinct substrings in $S$.
4. `4 K`: Find the $K$-th lexicographically smallest distinct substring ($1$-based rank $K$).

### Indexing Summary

- **String Characters**: `0-based` ($0 \dots N - 1$)
- **Automaton States**: `0-based` (Root state is `0`)
- **Rank $K$**: `1-based` ($1 \dots \text{total distinct substrings}$)

### Input Format

- The first line contains the string $S$.
- The second line contains an integer $Q$ (the number of queries).
- The next $Q$ lines describe the queries:
  - `1 T`
  - `2 T`
  - `3`
  - `4 K`

### Output Format

- For each query, print the corresponding answer on a new line.

### Constraints

- $1 \le |S| \le 2 \cdot 10^5$
- $1 \le Q \le 2 \cdot 10^5$
- $\sum |T| \le 5 \cdot 10^5$
- Strings consist solely of lowercase English letters (`'a'`–`'z'`).

---

### Example

#### Input

```text
aabaa
4
1 ab
2 a
3
4 5
```

#### Output

```text
YES
4
8
aba
```
