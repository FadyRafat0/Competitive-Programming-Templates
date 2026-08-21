#include <bits/stdc++.h>
using namespace std;

/*
  Suffix Array & LCP Array (O(N log N))
  --------------------------------------
  * INDEXING:
      - Input string: 0-BASED [0 ... |S| - 1].
      - p[0]   = |S| (represents terminal '\0').
      - p[1..N]= 0-BASED starting indices of non-empty suffixes in sorted order.
      - c[i]   = 0-BASED rank of the suffix starting at index i.
      - lcp[i] = Length of LCP between sorted suffixes p[i] and p[i - 1].
  * COMPLEXITY:
      - Build: O(N log N) time, O(N) space.
      - Substring / Pattern queries: O(|T| log N) or O(1).
*/

// 0->Based
struct SuffixArray {
    int n;  // Size of string + 1 (including terminal '\0')
    vector<int> p, c, lcp;
    string s;

    // 0->Based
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

        k = 0;
        for (int i = 0; i < n - 1; i++) {
            while (s[i + k] == s[p[c[i] - 1] + k])
                k++;
            lcp[c[i]] = k;
            k = max(k - 1, 0);
        }
    }

    // 0->Based rank k (1 <= k < n)
    // Returns: the k-th lexicographically smallest non-empty suffix
    string getKthSuffix(int k) {
        return s.substr(p[k], s.size() - p[k] - 1);
    }

    // ================================ COMMON QUERIES ================================

    // 0->Based
    // Returns: Total number of DISTINCT substrings in S
    long long count_distinct_substrings() {
        long long total = 0;
        int orig_n = n - 1;
        for (int i = 1; i <= orig_n; ++i) {
            total += (orig_n - p[i]) - lcp[i];
        }
        return total;
    }

    // 1->Based rank k
    // Returns: The k-th lexicographically smallest DISTINCT substring (empty string if k > total)
    string kth_distinct_substring(long long k) {
        int orig_n = n - 1;
        for (int i = 1; i <= orig_n; ++i) {
            long long new_substrings = (orig_n - p[i]) - lcp[i];
            if (k <= new_substrings) {
                return s.substr(p[i], lcp[i] + k);
            }
            k -= new_substrings;
        }
        return "";
    }

    // 0->Based string query
    // Returns: [L, R] range in suffix array p[1 ... n-1] where pattern t occurs as a prefix (or
    // {-1, -1} if not found)
    pair<int, int> pattern_range(const string& t) {
        int orig_n = n - 1;
        int m = t.size();

        int low = 1, high = orig_n, first = -1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (s.compare(p[mid], min(m, orig_n - p[mid]), t) >= 0) {
                first = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        if (first == -1 || s.compare(p[first], min(m, orig_n - p[first]), t) != 0)
            return {-1, -1};

        low = first, high = orig_n;
        int last = first;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (s.compare(p[mid], min(m, orig_n - p[mid]), t) == 0) {
                last = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return {first, last};
    }

    // 0->Based string query
    // Returns: Number of times pattern t occurs in S
    int count_occurrences(const string& t) {
        auto [l, r] = pattern_range(t);
        if (l == -1)
            return 0;
        return r - l + 1;
    }

    // 0->Based string query
    // Returns: Number of DISTINCT substrings of S that are strictly LESS than string t
    // For (<= t): call `count_distinct_less_equal(t)`
    long long count_distinct_less(const string& t) {
        int orig_n = n - 1;
        int m = t.size();
        long long ans = 0;

        for (int i = 1; i <= orig_n; ++i) {
            int len = orig_n - p[i];
            int common = 0;
            while (common < min(len, m) && s[p[i] + common] == t[common]) {
                common++;
            }

            if (common == min(len, m)) {
                // Suffix is a prefix of t, or t is a prefix of suffix
                if (len < m) {
                    // Suffix is strictly shorter -> all its distinct prefixes are < t
                    ans += max(0, len - lcp[i]);
                } else {
                    // t is a prefix of this suffix -> only prefixes of length < m are < t
                    int valid_len = min(len, m - 1);
                    if (valid_len > lcp[i])
                        ans += (valid_len - lcp[i]);
                    break;
                }
            } else if (s[p[i] + common] < t[common]) {
                // Suffix diverges and is lexicographically smaller -> all its new prefixes are < t
                ans += max(0, len - lcp[i]);
            } else {
                // Suffix is greater -> no further suffixes in the sorted order will be < t
                break;
            }
        }
        return ans;
    }

    // 0->Based string query
    // Returns: Number of DISTINCT substrings of S that are LESS THAN OR EQUAL to string t
    long long count_distinct_less_equal(const string& t) {
        return count_distinct_less(t) + (count_occurrences(t) > 0 ? 1 : 0);
    }

    // 0->Based string query
    // Returns: Number of ALL (non-distinct) substrings of S strictly LESS than string t
    long long count_all_less(const string& t) {
        int orig_n = n - 1;
        int m = t.size();
        long long ans = 0;

        for (int i = 1; i <= orig_n; ++i) {
            int len = orig_n - p[i];
            int common = 0;
            while (common < min(len, m) && s[p[i] + common] == t[common]) {
                common++;
            }

            if (common == min(len, m)) {
                if (len < m) {
                    ans += len;
                } else {
                    ans += (m - 1);
                    break;
                }
            } else if (s[p[i] + common] < t[common]) {
                ans += len;
            } else {
                break;
            }
        }
        return ans;
    }

    // 0->Based string query
    // Returns: Number of ALL (non-distinct) substrings of S LESS THAN OR EQUAL to string t
    long long count_all_less_equal(const string& t) {
        return count_all_less(t) + count_occurrences(t);
    }
};