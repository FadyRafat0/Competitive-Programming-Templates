#include <bits/stdc++.h>
using namespace std;

/*
  String Trie (Prefix Tree)
  -------------------------
  - Alphabet: Lowercase English ('a' - 'z').
  - p: Number of words having this prefix.
  - en: Number of words ending at this node.
  - Complexity: O(|S|) per insertion and query.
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