int const N = 2e5 + 10;
int sz[N], lvl[N], par[N], head[N], big[N], id[N], vals[N], n, timer = 0;
vector<int> adj[N];
void dfs(int u, int p) {
    sz[u] = 1;
    for (auto &v : adj[u]) {
        if (v == p) continue;
        lvl[v] = lvl[u] + 1;
        par[v] = u;
        dfs(v, u);
        sz[u] += sz[v];
        if (sz[v] > sz[big[u]])
            big[u] = v;
    }
}
void flat(int u, int p) {
    id[u] = timer++;
    if (big[u]) {
        head[big[u]] = head[u];
        flat(big[u], u);
    }
    for (auto &v : adj[u]) {
        if (v == p || v == big[u]) continue;
        head[v] = v;
        flat(v, u);
    }
}
void init(int n) {
    for (int i = 1; i <= n; ++i) big[i] = 0;
    timer = 0;
    head[1] = 1;
    dfs(1, 1);
    flat(1, 1);
}
vector<pair<int, int>> path(int u, int v) {
    vector<pair<int, int>> ret;
    while (true) {
        if (head[u] == head[v]) {
            if (lvl[u] > lvl[v]) swap(u, v);
            // If Working In Edges -> {id[u] + 1, id[v]}
            ret.emplace_back(id[u], id[v]); 
            break;
        }
        if (lvl[head[u]] < lvl[head[v]]) swap(u, v);
        ret.emplace_back(id[head[u]], id[u]);
        u = par[head[u]];
    }
    return ret;
}
// Consecutive
Node getAns(int u, int v) {
    vector<pair<int, int>> a, b;
    while (true) {
        if (head[u] == head[v]) {
            if (lvl[u] > lvl[v]) a.emplace_back(id[v], id[u]);
            else b.emplace_back(id[u], id[v]);
            break;
        }
        if (lvl[head[u]] > lvl[head[v]]) {
            a.emplace_back(id[head[u]], id[u]);
            u = par[head[u]];
        }
        else {
            b.emplace_back(id[head[v]], id[v]);
            v = par[head[v]];
        }
    }
    // A -> (From Lca To u) , B -> (From Lca To v)
    reverse(all(b));
    Node ret;
    for (auto &[l, r] : a) {
        // Ans Here Is Reveresed
    }
    for (auto &[l, r] : b) {
    }
    return ret;
}