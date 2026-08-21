#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Applicability: Interval DP with Quadrangle Inequality & Monotonicity on cost:
      * C(a, c) + C(b, d) <= C(a, d) + C(b, c) for a <= b <= c <= d
      * C(b, c) <= C(a, d) for a <= b <= c <= d
  - Optimality Monotonicity: opt[i][j - 1] <= opt[i][j] <= opt[i + 1][j].
  - 0-based indexing used: state space [0 ... n - 1].
  - Time Complexity: O(N^2) instead of standard O(N^3).
*/

const int N = 5e3 + 5;
const long long INF = 1e18;

long long dp[N][N];
int opt[N][N];
long long pref[N];

// Cost function: range sum from i to j (0-based)
long long C(int i, int j) {
    return pref[j + 1] - pref[i];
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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    pref[0] = 0;
    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;
        pref[i + 1] = pref[i] + x;
    }

    cout << calc(n) << "\n";

    return 0;
}