#include <bits/stdc++.h>
using namespace std;

/*
  1D Sparse Table (Static Range Idempotent Query)
  -----------------------------------------------
  * INDEXING: 0-BASED [0 ... N - 1].
  * COMPLEXITY:
      - Build: O(N log N)
      - Query: O(1)
  * USAGE: Idempotent operations only (min, max, gcd, bitwise AND/OR).
*/

// 0->Based
struct SparseTable {
    vector<vector<int>> table;
    vector<int> lg;

    int merge(int a, int b) {
        return min(a, b);  // TODO: Edit operation (min, max, gcd, &, |)
    }

    // 0->Based
    SparseTable(const vector<int>& v) {
        int n = v.size();
        lg = vector<int>(n + 5);
        for (int i = 2; i <= n; ++i)
            lg[i] = lg[i / 2] + 1;

        table = vector<vector<int>>(n + 5, vector<int>(lg[n] + 5));
        for (int i = 0; i < n; ++i)
            table[i][0] = v[i];

        for (int sz = 1; sz <= lg[n]; ++sz)
            for (int i = 0; i + (1 << sz) - 1 < n; ++i)
                table[i][sz] = merge(table[i][sz - 1], table[i + (1 << (sz - 1))][sz - 1]);
    }

    // 0->Based
    // Returns: merged answer in range [l, r] in O(1)
    int query(int l, int r) {
        int x = lg[r - l + 1];
        return merge(table[l][x], table[r - (1 << x) + 1][x]);
    }
};