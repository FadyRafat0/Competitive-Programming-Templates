#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Alphabet: Lowercase English ('a' - 'z'). Adjust get() and C for other character sets.
  - Construction: ALWAYS call compute() AFTER inserting all patterns and BEFORE querying.
  - Indexing: Pass unique 0-based indices for each pattern into add_pattern.
  - Multiple test cases: Create a new AC instance or clear/reinitialize all vectors.
*/

struct AC {
    int N;
    int const C = 26;
    vector<vector<int>> next, out;
    vector<int> link, out_link, cnt;

    AC() : N(0) {
        node();  // Initialize root node (0)
    }

    int node() {
        link.emplace_back(0);
        out_link.emplace_back(0);
        next.emplace_back(C, 0);
        out.emplace_back(0);
        cnt.emplace_back(0);
        return N++;
    }

    int get(char c) {
        return c - 'a';
    }

    // Inserts a pattern into the trie
    int add_pattern(const string& s, int idx) {
        int u = 0;
        for (auto& c : s) {
            if (next[u][get(c)] == 0) {
                next[u][get(c)] = node();
            }
            u = next[u][get(c)];
        }
        out[u].push_back(idx);  // Associate pattern index with the terminal node
        cnt[u]++;
        return u;
    }

    // Builds failure transitions (link) and output jumps (out_link) via BFS
    void compute() {
        queue<int> q;
        q.push(0);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int c = 0; c < C; ++c) {
                int v = next[u][c];
                if (v == 0) {
                    // Trie graph transition shortcut
                    next[u][c] = next[link[u]][c];
                } else {
                    // Set suffix link
                    link[v] = (u ? next[link[u]][c] : 0);
                    // Point directly to the nearest terminal suffix ancestor
                    out_link[v] = (out[link[v]].size() ? link[v] : out_link[link[v]]);
                    q.push(v);
                }
            }
        }
    }

    // Returns all 0-based starting positions for each pattern in text s
    vector<vector<int>> get_ans(const string& s, const vector<string>& patterns) {
        int n = patterns.size();
        vector<vector<int>> ret(n);
        int u = 0;

        for (int i = 0; i < (int)s.size(); ++i) {
            u = next[u][get(s[i])];
            // Traverse dictionary suffix links to collect all ending matches at index i
            for (int v = u; v; v = out_link[v]) {
                for (auto& idx : out[v]) {
                    ret[idx].push_back(i - patterns[idx].size() + 1);
                }
            }
        }
        return ret;
    }

    // Returns total count of all pattern occurrences in text s
    int get_occ(const string& s) {
        int u = 0, ret = 0;
        for (auto& c : s) {
            u = next[u][get(c)];
            for (int v = u; v; v = out_link[v]) {
                ret += cnt[v];
            }
        }
        return ret;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s;
    cin >> s;

    int k;
    cin >> k;

    vector<string> patterns(k);
    AC ac;

    for (int i = 0; i < k; ++i) {
        cin >> patterns[i];
        ac.add_pattern(patterns[i], i);
    }

    // Build the automaton links before matching
    ac.compute();

    vector<vector<int>> matches = ac.get_ans(s, patterns);

    for (int i = 0; i < k; ++i) {
        cout << matches[i].size() << ":";
        for (int idx : matches[i]) {
            cout << " " << idx;
        }
        cout << "\n";
    }

    return 0;
}