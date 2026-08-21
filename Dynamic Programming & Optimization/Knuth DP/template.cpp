#include <bits/stdc++.h>
using namespace std;

/*
  Knuth's DP Optimization
  -----------------------
  - Condition: opt[i][j - 1] <= opt[i][j] <= opt[i + 1][j]
  - Requirements on Cost C(i, j):
      1. Quadrangle Inequality: C(a, c) + C(b, d) <= C(a, d) + C(b, c) for a <= b <= c <= d
      2. Monotonicity: C(b, c) <= C(a, d) for a <= b <= c <= d
  - Complexity: O(N^2) time, O(N^2) memory.
  - Indexing: 0-based intervals [0 ... n - 1].
*/

const int N = 5e3 + 5;
const long long INF = 1e18;

long long dp[N][N];
int opt[N][N];

long long C(int i, int j) {
    // TODO: Implement interval cost function for range [i, j]
    return (j - i + 1);
}

long long calc(int n) {
    for (int i = 0; i < n; i++) {
        opt[i][i] = i;
        dp[i][i] = 0;
    }

    for (int i = n - 2; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) {
            long long mn = INF;
            long long cost = C(i, j);

            for (int k = opt[i][j - 1]; k <= min(j - 1, opt[i + 1][j]); k++) {
                long long cur = dp[i][k] + dp[k + 1][j] + cost;
                if (mn >= cur) {
                    mn = cur;
                    opt[i][j] = k;
                }
            }

            dp[i][j] = mn;
        }
    }

    return dp[0][n - 1];
}