# Competitive Programming Templates

This repository is a curated collection of C++ templates and example solutions for competitive programming. It is organized by algorithmic topic and is meant to be a fast-reference toolkit for contests, not a single monolithic library.

The repo is especially useful for:

- Data structures
- Graph algorithms
- Dynamic programming optimizations
- String algorithms
- Math and hashing tricks

## What is in this repo?

Each topic folder contains implementations that are usually structured like this:

- `template.cpp`: reusable template / implementation
- `solution.cpp`: solution to a sample problem
- `problem.md`: problem statement or notes

Most templates are written in a contest-friendly style using `bits/stdc++.h` and focus on clarity, performance, and easy adaptation.

> Important: this repository is not a single compiled library or package. It is a topic-based archive of templates and solved examples.

---

## Repository structure

```text
Competitive-Programming-Templates/
├── Data Structures/
│   ├── 2D Fenwick Tree/
│   ├── 2D Sparse Table/
│   ├── Bitset/
│   ├── Convex Hull Trick (CHT)/
│   ├── Disjoint Set Union (DSU)/
│   ├── Disjoint Set Union with Rollback (DSU Rollback)/
│   ├── Dynamic Connectivity/
│   ├── Dynamic Lazy Segment Tree/
│   ├── Dynamic Persistent Segment Tree/
│   ├── Dynamic Segment Tree/
│   ├── Fewnick Tree/
│   ├── Lazy Segment Tree/
│   ├── Mo Algorithm/
│   ├── Mo With DSU/
│   ├── Monotonic Stack/
│   ├── Ordered Set/
│   ├── Persistent Segment Tree/
│   ├── Segment Tree/
│   ├── Sparse Table/
│   ├── Sqrt Decomposition (SQRT)/
│   └── Trie/
│
├── Dynamic Programming & Optimization/
│   ├── Aliens Trick/
│   ├── Divide&Conquer DP (DC DP)/
│   └── Knuth DP/
│
├── Graph Theory & Trees/
│   ├── Block Cut Tree (BCT)/
│   ├── Centroid Decomposition/
│   ├── Dinic/
│   ├── Heavy-Light Decomposition (HLD)/
│   ├── Khun Matching/
│   ├── Lowest Common Ancestor (LCA)/
│   ├── Sack/
│   ├── Strongly Connected Component (SCC Kosaraju's Algorithm)/
│   └── Trajan/
│
├── Math & Hashing/
│   └── Xor Hashing/
│
├── Strings/
│   ├── AhoCorasick/
│   ├── Hashing/
│   ├── Knuth-Morris-Pratt (KMP)/
│   ├── Manacher/
│   ├── Suffix Array/
│   └── Suffix Automaton/
│
├── README.md
└── .git/
```

---

## Example categories

### Data structures

- Segment tree
- Lazy segment tree
- Persistent and dynamic segment trees
- Dynamic connectivity
- Fenwick tree variants
- DSU and rollback DSU
- Ordered sets and bitsets
- Mo's algorithm and Mo with DSU

### Dynamic programming

- Divide and conquer DP
- Knuth optimization
- Aliens trick

### Graph theory

- Dinic maximum flow
- Heavy-light decomposition
- Centroid decomposition
- LCA
- SCC and bridge/tree decomposition
- Matching

### Strings

- KMP
- Hashing
- Manacher
- Suffix array
- Suffix automaton
- Aho-Corasick

### Math and hashing

- XOR hashing
- Number-theory and hashing utilities

---

## Usage notes

- Most implementations assume 0-based indexing unless explicitly mentioned.
- Several templates are designed to be copied into a contest solution and edited minimally.
- Some folders include both a template and a sample problem solution to explain the idea in context.
- This repo is best used as a reference and starting point rather than as a dependency-based library.

---

## Typical compile command

```bash
g++ -std=c++20 -O2 -Wall -Wextra -pedantic template.cpp -o template
```

---

## Contributing

If you want to improve this repo, keep the organization consistent:

- add a new topic folder when appropriate
- keep templates compact and contest-friendly
- document indexing and complexity clearly
- include examples when the idea is non-trivial

This repository is meant to grow as a practical competitive programming toolbox.
