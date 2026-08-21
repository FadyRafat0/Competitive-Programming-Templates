#include <bits/stdc++.h>
using namespace std;

/*
  INDEXING CONVENTIONS:
  ---------------------
  - Original string length: N = |S|.
  - Suffix Array internal size: n = N + 1 (includes terminal '\0').
  - p[0]   : Index of empty suffix '\0' (always N).
  - p[1..N]: 0-BASED starting indices of non-empty suffixes in sorted order.
  - c[i]   : Rank of suffix starting at index i (0-BASED string index -> rank in [0 ... n-1]).
  - lcp[i] : Length of LCP between suffix p[i] and suffix p[i - 1].
      * lcp[1] = LCP(p[1], '\0') = 0
      * lcp[2..N] = LCP between consecutive non-empty suffixes

  COMPLEXITY:
  -----------
  - Time Complexity:  O(N log N) construction (Radix sort in doubling steps + Kasai's algorithm).
  - Space Complexity: O(N) auxiliary space.
*/

// O(N log N)
struct SuffixArray {
    int n;
    // p   -> 0-based starting index in S of the i-th lexicographically smallest suffix
    // c   -> Rank/equivalence class of suffix starting at index i (0-based string index)
    // lcp -> LCP between suffix p[i] and suffix p[i - 1]
    vector<int> p, c, lcp;
    string s;

    // 0->Based string input
    SuffixArray(string s) {
        s += '\0';
        this->s = s;
        n = s.size();
        p = c = lcp = vector<int>(n);

        for (int i = 0; i < n; i++)
            p[i] = i;
        sort(p.begin(), p.end(), [&](int a, int b) { return s[a] < s[b]; });
        for (int i = 1; i < n; i++)
            c[p[i]] = c[p[i - 1]] + (s[p[i]] != s[p[i - 1]]);

        int k = 0;
        while ((1 << k) < n) {
            for (int i = 0; i < n; i++)
                p[i] = (p[i] - (1 << k) + n) % n;
            vector<int> idx(n), nc(n), temp = p;
            for (auto x : c)
                idx[x]++;
            for (int i = 1; i < n; i++)
                idx[i] += idx[i - 1];
            for (int i = n - 1; i >= 0; i--)
                p[--idx[c[temp[i]]]] = temp[i];
            for (int i = 1; i < n; i++)
                nc[p[i]] = nc[p[i - 1]] + (make_pair(c[p[i]], c[(p[i] + (1 << k)) % n]) !=
                                           make_pair(c[p[i - 1]], c[(p[i - 1] + (1 << k)) % n]));
            c = nc;
            k++;
        }

        // Kasai's algorithm for LCP construction
        k = 0;
        for (int i = 0; i < n - 1; i++) {
            while (s[i + k] == s[p[c[i] - 1] + k])
                k++;
            lcp[c[i]] = k;
            k = max(k - 1, 0);
        }
    }

    // 0->Based rank k (1 <= k < n for non-empty suffixes)
    string getKthSuffix(int k) {
        return s.substr(p[k], s.size() - p[k] - 1);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s;
    if (!(cin >> s))
        return 0;

    SuffixArray sa(s);
    int n = s.size();

    // Suffix array of non-empty suffixes (p[1 ... n])
    for (int i = 1; i <= n; ++i) {
        cout << sa.p[i] << (i == n ? "" : " ");
    }
    cout << "\n";

    // LCP array between consecutive non-empty suffixes (lcp[2 ... n])
    for (int i = 2; i <= n; ++i) {
        cout << sa.lcp[i] << (i == n ? "" : " ");
    }
    cout << "\n";

    return 0;
}