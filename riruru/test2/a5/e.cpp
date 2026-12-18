#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> sz;

void dfs(int node, int parent) {
    sz[node] = 1;
    for (int nxt : adj[node]) {
        if (nxt != parent) {
            dfs(nxt, node);
            sz[node] += sz[nxt];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, r;
    if (!(cin >> n >> r)) return 0;

    adj.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    sz.assign(n + 1, 0);
    dfs(r, 0);

    int q;
    cin >> q;
    while (q--) {
        int x;
        cin >> x;
        cout << sz[x] << '\n';
    }

    return 0;
}