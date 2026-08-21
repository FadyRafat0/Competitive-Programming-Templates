#include <bits/stdc++.h>
using namespace std;

/*
  Binary Trie (XOR Maximum / Minimum)
  -----------------------------------
  - Bit: 30 for <= 10^9, 61 for long long.
  - Supports: Dynamic insertion, deletion, max XOR query, min XOR query in O(Bit).
  - tree[idx].p: Count of active numbers passing through this node.
*/

struct Trie {
    int const Bit = 30;
    struct Node {
        int vis[2]{};
        int p = 0;
    };

    vector<Node> tree;
    Trie() {
        tree.emplace_back();
    }

    void insert(int x) {
        int idx = 0;
        for (int i = Bit; i >= 0; --i) {
            int j = (1ll << i);
            bool cur = (x & j);
            if (!tree[idx].vis[cur]) {
                tree[idx].vis[cur] = tree.size();
                tree.emplace_back();
            }
            idx = tree[idx].vis[cur];
            tree[idx].p++;
        }
    }

    void erase(int x) {
        int idx = 0;
        for (int i = Bit; i >= 0; --i) {
            int j = (1ll << i);
            bool cur = (x & j);
            idx = tree[idx].vis[cur];
            tree[idx].p--;
        }
    }

    int mx_xor(int x) {
        int ret = 0, idx = 0;
        for (int i = Bit; i >= 0; --i) {
            int j = (1ll << i);
            bool cur = !(x & j);
            if (tree[tree[idx].vis[cur]].p == 0)
                cur = !cur;
            else
                ret |= j;

            idx = tree[idx].vis[cur];
        }
        return ret;
    }

    int mn_xor(int x) {
        int ret = 0, idx = 0;
        for (int i = Bit; i >= 0; --i) {
            int j = (1ll << i);
            bool cur = (x & j);
            if (tree[tree[idx].vis[cur]].p == 0) {
                cur = !cur;
                ret |= j;
            }
            idx = tree[idx].vis[cur];
        }
        return ret;
    }
};