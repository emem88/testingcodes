#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> parent(n + 1), sz(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }

    auto find_set = [&](auto& self, int v) -> int {
        if (parent[v] == v) return v;
        return parent[v] = self(self, parent[v]);
    };

    for (int i = 0; i < k; i++) {
        int a, b;
        cin >> a >> b;
        int ra = find_set(find_set, a);
        int rb = find_set(find_set, b);

        if (ra != rb) {
            if (sz[ra] < sz[rb]) swap(ra, rb);
            parent[rb] = ra;
            sz[ra] += sz[rb];
        }

        cout << sz[ra] << "\n";
    }

    return 0;
}