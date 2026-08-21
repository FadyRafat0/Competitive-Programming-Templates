#include <bits/stdc++.h>
using namespace std;

/*
  Sqrt Decomposition (Point Update, Range Query)
  -----------------------------------------------
  * INDEXING: 0-BASED [0 ... n - 1].
  * COMPLEXITY:
      - Build:  O(N)
      - Update: O(1) or O(SQ)
      - Query:  O(sqrt(N))
  * SQ: Set to ~sqrt(N) (e.g., 320 for 1e5, 450 for 2e5).
*/

const int N = 1e5 + 5, SQ = 320;
int a[N], b[N / SQ + 5], n;

// 0->Based
// Rebuilds aggregate for block 'bn'
void build(int bn) {
    b[bn] = 0;  // TODO: Identity element (0 for sum, INF for min)
    for (int i = bn * SQ; i < min(n, (bn + 1) * SQ); ++i) {
        b[bn] += a[i];  // TODO: Combine logic (+, min, max)
    }
}

// 0->Based
// Updates element at 'idx' and refreshes its corresponding block
void update(int idx, int val) {
    a[idx] = val;
    build(idx / SQ);
}

// 0->Based
// Returns: Aggregated answer in range [l ... r] in O(sqrt(N))
int query(int l, int r) {
    int ret = 0;  // TODO: Identity element
    for (int i = l; i <= r;) {
        if (i % SQ == 0 && i + SQ - 1 <= r) {
            ret += b[i / SQ];  // TODO: Full block logic
            i += SQ;
        } else {
            ret += a[i];  // TODO: Single element logic
            i++;
        }
    }
    return ret;
}