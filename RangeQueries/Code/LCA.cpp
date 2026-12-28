#include <bits/stdc++.h>
using namespace std;

struct LCA {
    int n, timer;
    vector<vector<int>> adj;
    vector<int> euler, depth, first;
    // Sparse table on (depth, euler_index) pairs
    int K;
    vector<vector<int>> table; // stores euler indices
    vector<int> lg;

    LCA(int n) : n(n), adj(n + 1), first(n + 1), timer(0) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u, int parent, int d) {
        first[u] = timer;
        euler.push_back(u);
        depth.push_back(d);
        timer++;

        for (int v : adj[u]) {
            if (v != parent) {
                dfs(v, u, d + 1);
                euler.push_back(u);
                depth.push_back(d);
                timer++;
            }
        }
    }

    void build(int root = 1) {
        dfs(root, -1, 0);

        int m = euler.size();
        K = __lg(m) + 1;
        table.assign(K, vector<int>(m));
        lg.resize(m + 1);

        lg[1] = 0;
        for (int i = 2; i <= m; i++)
            lg[i] = lg[i / 2] + 1;

        // Base: table[0][i] = i (index itself)
        for (int i = 0; i < m; i++)
            table[0][i] = i;

        // Fill: pick index with smaller depth
        for (int k = 1; k < K; k++) {
            for (int i = 0; i + (1 << k) - 1 < m; i++) {
                int left = table[k-1][i];
                int right = table[k-1][i + (1 << (k-1))];
                table[k][i] = (depth[left] <= depth[right]) ? left : right;
            }
        }
    }

    int query(int u, int v) {
        int l = first[u], r = first[v];
        if (l > r) swap(l, r);
        int k = lg[r - l + 1];
        int left = table[k][l];
        int right = table[k][r - (1 << k) + 1];
        return euler[(depth[left] <= depth[right]) ? left : right];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    LCA lca(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        lca.add_edge(u, v);
    }

    lca.build(1);

    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << lca.query(u, v) << "\n";
    }

    return 0;
}