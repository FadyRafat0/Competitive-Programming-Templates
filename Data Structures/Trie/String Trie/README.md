# Prefix Count Queries (String Trie)

You are given a dictionary of $N$ words and $Q$ query strings.

For each query string $P$, determine how many words in the dictionary have $P$ as a prefix. If no word has $P$ as a prefix, output `-1`.

### Input Format

- First line contains two integers $N$ and $Q$.
- The next $N$ lines each contain a dictionary word $S_i$.
- The next $Q$ lines each contain a query string $P_j$.

### Output Format

- For each query, print the number of words having $P_j$ as a prefix, or `-1` if no such word exists.

### Constraints

- $1 \le N, Q \le 10^5$
- $1 \le \sum |S_i|, \sum |P_j| \le 10^6$
- All strings consist of lowercase English letters (`'a'`–`'z'`).

---

### Example

#### Input

```text
5 3
apple
app
application
banana
band
app
ban
cat
```

#### Output

```text
3
2
-1
```
