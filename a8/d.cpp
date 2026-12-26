#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
    long long w;
    bool operator<(const Edge& other) const {
        return w > other.w;
    }
};

void solve() {
    int n, m, s, d;
    cin >> n >> m >> s >> d;

    vector<int> u(m), v(m);
    vector<long long> w(m);
    for (int i = 0; i < m; i++) cin >> u[i];
    for (int i = 0; i < m; i++) cin >> v[i];
    for (int i = 0; i < m; i++) cin >> w[i];

    if (s == d) {
        cout << 0 << "\n";
        return;
    }

    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        edges[i] = {u[i], v[i], w[i]};
    }
    sort(edges.begin(), edges.end());

    vector<int> parent(n + 1), sz(n + 1, 1);
    for (int i = 1; i <= n; i++) parent[i] = i;

    auto find_set = [&](auto& self, int x) -> int {
        if (parent[x] == x) return x;
        return parent[x] = self(self, parent[x]);
    };

    auto unite = [&](int a, int b) {
        int ra = find_set(find_set, a);
        int rb = find_set(find_set, b);
        if (ra != rb) {
            if (sz[ra] < sz[rb]) swap(ra, rb);
            parent[rb] = ra;
            sz[ra] += sz[rb];
        }
    };

    for (const auto& e : edges) {
        unite(e.u, e.v);
        if (find_set(find_set, s) == find_set(find_set, d)) {
            cout << e.w << "\n";
            return;
        }
    }

    cout << 0 << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}