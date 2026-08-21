# Multi-Pattern Matching (Aho-Corasick)

You are given a primary text string `S` and a list of `K` distinct pattern strings `P_1, P_2, ..., P_K`.

Find all 0-based starting indices where each pattern appears as a contiguous substring in `S`.

### Input Format

- First line contains a single string `S` (the main text).
- Second line contains an integer `K` (the number of patterns).
- The next `K` lines each contain a pattern string `P_i`.

### Output Format

- Print `K` lines.
- For each pattern `i` (from `0` to `K - 1`), print the number of occurrences followed by a colon `:`, then the 0-based starting indices separated by spaces.

### Constraints

- $1 \le |S| \le 10^5$
- $1 \le K \le 10^4$
- $\sum |P_i| \le 10^5$
- All strings consist of lowercase English letters (`'a'`–`'z'`).

---

### Example

#### Input

```text
ahocorasickalgorithm
3
a
algo
corasick
```

#### Output

```text
3: 0 4 11
1: 11
1: 3
```
