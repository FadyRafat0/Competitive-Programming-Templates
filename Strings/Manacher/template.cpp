#include <bits/stdc++.h>
using namespace std;

/*
  Manacher's Algorithm
  --------------------
  - Computes maximal palindromic radii for all centers in linear time.
  - Complexity:
      * Build: O(N) time and memory.
      * is_palindrome(l, r): O(1) time.
  - Representations:
      * p[1][i] = floor((max odd-length palindrome centered at i) / 2)
      * p[0][i] = (max even-length palindrome with right center at i) / 2
*/

struct Manacher {
    vector<int> p[2];
    string s;
    int max_len = 0, start_idx = 0;

    Manacher(string s) {
        this->s = s;
        int n = s.size();
        p[0].resize(n + 1);
        p[1].resize(n);
        for (int z = 0; z < 2; z++) {
            for (int i = 0, l = 0, r = 0; i < n; i++) {
                int t = r - i + !z;
                if (i < r)
                    p[z][i] = min(t, p[z][l + t]);
                int L = i - p[z][i], R = i + p[z][i] - !z;
                while (L >= 1 && R + 1 < n && s[L - 1] == s[R + 1])
                    p[z][i]++, L--, R++;
                if (R > r)
                    l = L, r = R;

                int len = 2 * p[z][i] + z;
                if (len > max_len) {
                    max_len = len;
                    start_idx = i - p[z][i];
                }
            }
        }
    }

    // 0-based range [l, r]
    bool is_palindrome(int l, int r) {
        int mid = (l + r + 1) / 2, len = r - l + 1;
        return 2 * p[len % 2][mid] + len % 2 >= len;
    }

    string longest_palindrom() {
        return s.substr(start_idx, max_len);
    }
};