# Connected Components with Rollback (Rollback DSU)

You are given a graph with $N$ vertices (numbered $1$ to $N$) and initially no edges.

Process $Q$ queries of three types:

1. `+ u v`: Add an undirected edge between vertex $u$ and vertex $v$.
2. `-`: Undo (roll back) the most recent edge addition.
3. `?`: Output the current number of connected components in the graph.

### Input Format

- The first line contains two integers $N$ and $Q$.
- The next $Q$ lines describe the queries: `+ u v`, `-`, or `?`.

### Output Format

- For each query of type `?`, print the number of connected components on a new line.

### Constraints

- $1 \le N \le 2 \cdot 10^5$
- $1 \le Q \le 3 \cdot 10^5$
- $1 \le u, v \le N$
- It is guaranteed that a `-` query is called only when there is at least one active edge addition to undo.

---

### Example

#### Input

```text
5 8
?
+ 1 2
+ 2 3
?
+ 4 5
?
-
?
```

#### Output

```text
5
3
2
3
```
