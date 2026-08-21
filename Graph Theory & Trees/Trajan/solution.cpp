#include <bits/stdc++.h>
using namespace std;

/*
  INDEXING CONVENTIONS:
  ---------------------
  - Array & Queries: 1-BASED [1 ... N].
  - Value Mapping (val[]): 1-BASED [1 ... MAX_VAL].
  - Prefix XOR Array (pref[]): 1-BASED [0 ... N].

  COMPLEXITY:
  -----------
  - Preprocessing: O(MAX_VAL + N)
  - Query:         O(1)
  - Collision:     ~2^{-64} probability per query
*/

// 64-bit high-entropy seed
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

const int MAX_VAL = 1e6 + 5;
unsigned long long val[MAX_VAL];

// 1->Based
// Initializes random 64-bit keys for all values in [1 ... max_val]
void init_hash(int max_val = 1e6) {
    for (int i = 1; i <= max_val; ++i) {
        val[i] = rng();
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q))
        return 0;

    init_hash(1e6);

    vector<int> a(n + 1);
    vector<unsigned long long> pref(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        // Prefix XOR: pref[i] = pref[i - 1] ^ val[a[i]]
        pref[i] = pref[i - 1] ^ val[a[i]];
    }

    while (q--) {
        int l, r;
        cin >> l >> r;

        // 1->Based
        // Subarray XOR is 0 iff every element in A[l ... r] appears an even number of times
        unsigned long long range_hash = pref[r] ^ pref[l - 1];

        if (range_hash == 0ULL) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}