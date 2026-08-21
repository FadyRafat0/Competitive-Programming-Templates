#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Alphabet: Lowercase english letters ('a' - 'z'). Adjust vis size and c = i - 'a' for others.
  - p: Stores the number of words sharing the current prefix.
  - en: Stores the count of words terminating exactly at this node.
  - query(): Returns prefix frequency or -1 if prefix does not exist in the Trie.
*/

struct Trie {
    struct Node {
        int vis[26]{};
        int p = 0, en = 0;
    };
    vector<Node> tree;

    Trie() {
        tree.emplace_back();
    }

    void insert(const string& s) {
        int idx = 0;
        for (auto& i : s) {
            int c = i - 'a';
            if (!tree[idx].vis[c]) {
                tree[idx].vis[c] = tree.size();
                tree.emplace_back();
            }
            idx = tree[idx].vis[c];
            tree[idx].p++;
        }
        tree[idx].en++;
    }

    int query(const string& s) {
        int idx = 0;
        for (auto& i : s) {
            int c = i - 'a';
            if (!tree[idx].vis[c])
                return -1;
            idx = tree[idx].vis[c];
        }
        return tree[idx].p;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    Trie trie;
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        trie.insert(s);
    }

    while (q--) {
        string p;
        cin >> p;
        cout << trie.query(p) << "\n";
    }

    return 0;
}