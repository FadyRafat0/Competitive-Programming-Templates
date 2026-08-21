# Pattern Searching (Knuth-Morris-Pratt Algorithm)

You are given a text string $S$ and a pattern string $T$.

Find all 0-based starting indices where the pattern $T$ appears as a contiguous substring in $S$.

### Input Format

- The first line contains the text string $S$.
- The second line contains the pattern string $T$.

### Output Format

- On the first line, print the total number of occurrences of $T$ in $S$.
- On the second line, print all 0-based starting indices in ascending order separated by spaces. If $T$ does not appear in $S$, leave the second line empty.

### Constraints

- $1 \le |T| \le |S| \le 10^6$
- Both strings consist of lowercase English letters (`'a'`–`'z'`).

---

### Example

#### Input

```text
abracadabra
abra
```

#### Output

```text
2
0 7
```
