#include <bits/stdc++.h>
using namespace std;

/*
  INDEXING CONVENTIONS:
  ---------------------
  - Array & Queries: 0-BASED [0 ... n - 1].
  - Blocks: 0-BASED [0 ... n / SQ].
  - Block Size: SQ = ceil(sqrt(N)) (approx. 320 for N = 1e5).

  COMPLEXITY:
  -----------
  - Build:  O(N)
  - Update: O(1) or O(SQ)
  - Query:  O(SQ)
  - Space:  O(N)
*/

const int N = 1e5 + 5, SQ = 320;
long long a[N], b[N / SQ + 5];
int n;

// 0->Based
// Rebuilds block 'bn' by aggregating elements from bn * SQ to (bn + 1) * SQ - 1
void build(int bn) {
    b[bn] = 0;
    for (int i = bn * SQ; i < min(n, (bn + 1) * SQ); ++i) {
        b[bn] += a[i];
    }
}

// 0->Based
// Point update: A[idx] = val in O(sqrt(N)) or O(1) if no need to rebuild the block
void update(int idx, long long val) {
    a[idx] = val;
    build(idx / SQ);
}

// 0->Based
// Returns: Range sum over [l ... r] in O(sqrt(N))
long long query(int l, int r) {
    long long sum = 0;
    for (int i = l; i <= r;) {
        if (i % SQ == 0 && i + SQ - 1 <= r) {
            sum += b[i / SQ];
            i += SQ;
        } else {
            sum += a[i];
            i++;
        }
    }
    return sum;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    if (!(cin >> n >> q))
        return 0;

    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // Build all blocks
    for (int bn = 0; bn * SQ < n; ++bn) {
        build(bn);
    }

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int idx;
            long long x;
            cin >> idx >> x;
            update(idx, x);
        } else {
            int l, r;
            cin >> l >> r;
            cout << query(l, r) << "\n";
        }
    }

    return 0;
}