# Count Paths of Length K in a Tree (Centroid Decomposition)

You are given an unweighted, undirected tree with $N$ vertices numbered from $1$ to $N$, and an integer $K$.

Find the number of simple paths in the tree that have a length of exactly $K$ edges (i.e., the number of unordered pairs of vertices $(u, v)$ with $u < v$ such that the distance between $u$ and $v$ is exactly $K$).

### Input Format

- The first line contains two integers $N$ and $K$.
- The next $N - 1$ lines each contain two integers $u$ and $v$, representing an edge between vertex $u$ and vertex $v$.

### Output Format

- Print a single integer: the number of pairs $(u, v)$ with $u < v$ having a distance of exactly $K$.

### Constraints

- $1 \le K \le N \le 10^5$
- $1 \le u, v \le N$, $u \ne v$

---

### Example

#### Input

```text
5 2
1 2
2 3
3 4
2 5
```

#### Output

```text
4
```
