#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    if (!(cin >> n >> m >> q)) return 0;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> comp(n + 1, 0);
    int comp_id = 0;

    for (int i = 1; i <= n; i++) {
        if (comp[i] == 0) {
            ++comp_id;
            queue<int> st;
            st.push(i);
            comp[i] = comp_id;
            while (!st.empty()) {
                int u = st.front();
                st.pop();
                for (int v : adj[u]) {
                    if (comp[v] == 0) {
                        comp[v] = comp_id;
                        st.push(v);
                    }
                }
            }
        }
    }

    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << (comp[x] == comp[y] ? "YES" : "NO") << '\n';
    }

    return 0;
}