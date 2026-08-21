#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Bitset Size (N): Must be a compile-time constant.
  - Complexity: Operations run in O(MAXS / 64), giving ~64x speedup over standard arrays/booleans.
  - Traversal: Use _Find_first() and _Find_next(i) to iterate over set bits in O((MAXS / 64) +
  count).
*/

const int MAXS = 100005;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    bitset<MAXS> dp;
    dp[0] = 1;  // Base case: subset sum of 0 is always achievable

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        dp |= (dp << x);  // Transition: add x to all currently reachable sums
    }

    // dp.count() gives total reachable sums including 0
    cout << dp.count() - 1 << "\n";

    // Iterate through all positive set bits using GCC built-in bitset iterators
    for (int i = dp._Find_next(0); i < MAXS; i = dp._Find_next(i)) {
        cout << i << " ";
    }
    cout << "\n";

    return 0;
}