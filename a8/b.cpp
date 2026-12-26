#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
    long long w;
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    sort(edges.begin(), edges.end());

    vector<int> parent(n + 1), sz(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }

    auto find_set = [&](auto& self, int x) -> int {
        if (parent[x] == x) return x;
        return parent[x] = self(self, parent[x]);
    };

    long long total_cost = 0;
    int merged_edges = 0;

    for (const auto& e : edges) {
        int ru = find_set(find_set, e.u);
        int rv = find_set(find_set, e.v);
        if (ru != rv) {
            if (sz[ru] < sz[rv]) swap(ru, rv);
            parent[rv] = ru;
            sz[ru] += sz[rv];
            total_cost += e.w;
            merged_edges++;
            if (merged_edges == n - 1) break;
        }
    }

    cout << total_cost << "\n";

    return 0;
}