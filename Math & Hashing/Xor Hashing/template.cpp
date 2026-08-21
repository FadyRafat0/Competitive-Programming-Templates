#include <bits/stdc++.h>
using namespace std;

/*
  64-Bit Random XOR / Multiset Hashing
  ------------------------------------
  * INDEXING:
      - Array elements & Queries: 1-BASED [1 ... N].
      - Random Key Lookup:        1-BASED [1 ... MAX_VAL] (or custom map/gp_hash_table).
      - Prefix Array:             1-BASED [0 ... N].
  * COMPLEXITY:
      - Hash Key Generation: O(MAX_VAL)
      - Subarray Query:      O(1)
  * USE CASES:
      1. Range Parity / Balanced Subarray: pref[r] ^ pref[l - 1] == 0 (each element even count).
      2. Multiset Equality: Replace '^' with '+' (modulo 2^64 integer addition hash).
      3. Permutation Subarray of [1 ... K]: Compare range sum-hash against precomputed prefix sum of
  val[1..K].
*/

// 64-bit random generator seeded with high-precision clock
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

// 1->Based
struct XORHasher {
    int max_val;
    vector<unsigned long long> val;
    vector<unsigned long long> pref;

    // max_val: maximum possible element value (1-based: 1..max_val)
    XORHasher(int max_val) : max_val(max_val), val(max_val + 1) {
        for (int i = 1; i <= max_val; ++i) {
            val[i] = rng();
        }
    }

    // 1->Based
    // Builds prefix XOR array over array 'a' of size n (1-indexed)
    void build(const vector<int>& a, int n) {
        pref.assign(n + 1, 0ULL);
        for (int i = 1; i <= n; ++i) {
            pref[i] = pref[i - 1] ^ val[a[i]];
            // For Multiset Equality: change '^' to '+' (addition hash)
        }
    }

    // 1->Based
    // Returns: XOR hash of subarray [l ... r] in O(1)
    unsigned long long query(int l, int r) {
        return pref[r] ^ pref[l - 1];
        // For Multiset Equality: return pref[r] - pref[l - 1];
    }

    // 1->Based
    // Returns: true if all elements in subarray A[l ... r] appear an EVEN number of times
    bool is_even_frequency(int l, int r) {
        return query(l, r) == 0ULL;
    }
};