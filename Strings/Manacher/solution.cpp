#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 0-based indexing used throughout for all strings and queries.
  - Radii storage:
      * p[1][i]: Palindrome radius for odd-length palindromes centered at i (length = 2 * p[1][i] +
  1).
      * p[0][i]: Palindrome radius for even-length palindromes with right center at i (length = 2 *
  p[0][i]).
  - Complexity:
      * Construction: O(|S|) time and O(|S|) space.
      * Substring palindrome queries: O(1) time per query.
*/

struct Manacher {
    vector<int> p[2];
    string s;
    int max_len = 0, start_idx = 0;

    Manacher(const string& s) {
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

    // Checks if substring S[l ... r] (0-based) is a palindrome in O(1)
    bool is_palindrome(int l, int r) {
        int mid = (l + r + 1) / 2, len = r - l + 1;
        return 2 * p[len % 2][mid] + len % 2 >= len;
    }

    // Returns the longest palindromic substring
    string longest_palindrom() {
        return s.substr(start_idx, max_len);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s;
    int q;
    if (!(cin >> s >> q))
        return 0;

    Manacher manacher(s);

    cout << manacher.longest_palindrom() << "\n";

    while (q--) {
        int l, r;
        cin >> l >> r;
        if (manacher.is_palindrome(l, r)) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}