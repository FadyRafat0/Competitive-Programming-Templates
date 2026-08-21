#include <bits/stdc++.h>
using namespace std;

/*
  Suffix Automaton (SAM)
  ----------------------
  * INDEXING:
      - Alphabet: 0-BASED lowercase English ('a' - 'z' -> 0 to 25).
      - States: 0-BASED (Root = 0, len = 0, link = -1).
  * COMPLEXITY:
      - Build: O(|S|) linear time and space (states <= 2*|S| - 1, transitions <= 3*|S| - 4).
      - Substring / Occurrence queries: O(|T|).
*/

// 0->Based
struct SuffixAutomaton {
    struct Node {
        int len, link, cnt = 0;
        array<int, 26> next{0};
        Node(int l = 0, int lk = -1) : len(l), link(lk) {}
    };

    vector<Node> st{{}};
    int last;

    void build(const string& s) {
        last = 0;
        for (char c : s)
            insert(c);
        compute_cnt();
    }

    void insert(char x) {
        int c = x - 'a';
        int p = last;

        // For General SAM (multiple strings):
        // if (st[p].next[c] != 0 && st[st[p].next[c]].len == st[p].len + 1) {
        //     last = st[p].next[c];
        //     st[last].cnt++;
        //     return;
        // }

        int cur = st.size();
        st.emplace_back(st[last].len + 1);
        st[cur].cnt++;

        while (p != -1 && st[p].next[c] == 0) {
            st[p].next[c] = cur;
            p = st[p].link;
        }

        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = st.size();
                st.emplace_back(st[p].len + 1);
                st[clone].next = st[q].next;
                st[clone].link = st[q].link;
                st[clone].cnt = 0;
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    // Propagates occurrences along suffix links in O(|S|)
    void compute_cnt() {
        int mx_len = 0;
        for (auto& s : st)
            mx_len = max(mx_len, s.len);

        vector<vector<int>> order(mx_len + 1);
        for (int i = 1; i < (int)st.size(); ++i) {
            order[st[i].len].push_back(i);
        }
        for (int i = mx_len; i >= 1; --i) {
            for (auto& v : order[i]) {
                st[st[v].link].cnt += st[v].cnt;
            }
        }
    }

    // ================================= COMMON QUERIES =================================

    // 0->Based string query
    // Returns: true if string t exists as a substring of S in O(|T|)
    bool contains(const string& t) {
        int u = 0;
        for (char ch : t) {
            int c = ch - 'a';
            if (st[u].next[c] == 0)
                return false;
            u = st[u].next[c];
        }
        return true;
    }

    // 0->Based string query
    // Returns: Total occurrences of substring t in S in O(|T|)
    int count_occurrences(const string& t) {
        int u = 0;
        for (char ch : t) {
            int c = ch - 'a';
            if (st[u].next[c] == 0)
                return 0;
            u = st[u].next[c];
        }
        return st[u].cnt;
    }

    // Returns: Total number of DISTINCT substrings in S in O(|S|)
    long long count_distinct_substrings() {
        long long total = 0;
        for (int i = 1; i < (int)st.size(); ++i) {
            total += st[i].len - st[st[i].link].len;
        }
        return total;
    }

    // 1->Based rank k
    // Returns: K-th lexicographically smallest DISTINCT substring
    string kth_distinct_substring(long long k) {
        int sz = st.size();
        vector<long long> dp(sz, 0);

        int mx_len = 0;
        for (auto& s : st)
            mx_len = max(mx_len, s.len);
        vector<vector<int>> order(mx_len + 1);
        for (int i = 0; i < sz; ++i)
            order[st[i].len].push_back(i);

        for (int len = mx_len; len >= 0; --len) {
            for (int u : order[len]) {
                dp[u] = 1;
                for (int c = 0; c < 26; ++c) {
                    if (st[u].next[c])
                        dp[u] += dp[st[u].next[c]];
                }
            }
        }

        if (k > dp[0] - 1)
            return "";

        string res = "";
        int u = 0;
        while (k > 0) {
            for (int c = 0; c < 26; ++c) {
                int v = st[u].next[c];
                if (!v)
                    continue;
                if (k <= dp[v]) {
                    res += (char)('a' + c);
                    k -= 1;
                    u = v;
                    break;
                } else {
                    k -= dp[v];
                }
            }
        }
        return res;
    }

    // 1->Based rank k
    // Returns: K-th lexicographically smallest substring WITH MULTIPLICITY
    string kth_all_substring(long long k) {
        int sz = st.size();
        vector<long long> dp(sz, 0);

        int mx_len = 0;
        for (auto& s : st)
            mx_len = max(mx_len, s.len);
        vector<vector<int>> order(mx_len + 1);
        for (int i = 0; i < sz; ++i)
            order[st[i].len].push_back(i);

        for (int len = mx_len; len >= 0; --len) {
            for (int u : order[len]) {
                dp[u] = st[u].cnt;
                for (int c = 0; c < 26; ++c) {
                    if (st[u].next[c])
                        dp[u] += dp[st[u].next[c]];
                }
            }
        }

        if (k > dp[0])
            return "";

        string res = "";
        int u = 0;
        while (k > 0) {
            for (int c = 0; c < 26; ++c) {
                int v = st[u].next[c];
                if (!v)
                    continue;
                if (k <= dp[v]) {
                    res += (char)('a' + c);
                    k -= st[v].cnt;
                    u = v;
                    break;
                } else {
                    k -= dp[v];
                }
            }
        }
        return res;
    }

    // 0->Based string query
    // Returns: Longest common substring between S and string t in O(|T|)
    string longest_common_substring(const string& t) {
        int u = 0, l = 0, best_len = 0, best_pos = 0;
        for (int i = 0; i < (int)t.size(); ++i) {
            int c = t[i] - 'a';
            while (u != 0 && st[u].next[c] == 0) {
                u = st[u].link;
                l = st[u].len;
            }
            if (st[u].next[c] != 0) {
                u = st[u].next[c];
                l++;
            }
            if (l > best_len) {
                best_len = l;
                best_pos = i;
            }
        }
        return t.substr(best_pos - best_len + 1, best_len);
    }
};