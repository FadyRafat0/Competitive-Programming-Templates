# Maximum Bipartite Matching (Kuhn's Algorithm)

There are $N$ applicants (numbered $1$ to $N$) and $M$ jobs (numbered $1$ to $M$). There are $E$ potential assignments where applicant $u$ is qualified for job $v$.

Each applicant can be assigned at most one job, and each job can be allocated to at most one applicant.

Find the maximum number of applicants that can be matched to jobs, and list the assigned pairs $(u, v)$.

### Input Format

- The first line contains three integers $N, M, E$ (number of applicants, number of jobs, and number of possible assignments).
- The next $E$ lines each contain two integers $u$ and $v$, representing that applicant $u$ is qualified for job $v$.

### Output Format

- On the first line, print $K$: the maximum number of matches.
- On the next $K$ lines, print two integers $u$ and $v$ representing an assigned match between applicant $u$ and job $v$.

### Constraints

- $1 \le N, M \le 1000$
- $1 \le E \le 5 \cdot 10^4$
- $1 \le u \le N$, $1 \le v \le M$

---

### Example

#### Input

```text
4 4 5
1 1
1 2
2 2
3 2
4 3
```

#### Output

```text
3
1 1
2 2
4 3
```
