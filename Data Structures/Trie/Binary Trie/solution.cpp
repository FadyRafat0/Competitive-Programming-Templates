#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Bit range: Bit = 30 covers integers up to 10^9 (2^30 - 1). For 64-bit integers, set Bit = 61.
  - Multiset: Initially contains 0 if required by the problem statement.
  - Safety: erase(x) assumes x exists in the trie with p > 0.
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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    cin >> q;

    Trie trie;
    trie.insert(0);  // S initially contains {0}

    while (q--) {
        char type;
        int x;
        cin >> type >> x;

        if (type == '+') {
            trie.insert(x);
        } else if (type == '-') {
            trie.erase(x);
        } else {
            cout << trie.mx_xor(x) << "\n";
        }
    }

    return 0;
}