#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string A, B;
    if (!(cin >> n >> A >> B)) return 0;

    vector<string> w(n);
    vector<vector<int>> starts_with(26);
    vector<bool> vis(n, false);
    queue<int> q;

    for (int i = 0; i < n; i++) {
        cin >> w[i];
        starts_with[w[i].front() - 'A'].push_back(i);
        if (w[i] == A) {
            vis[i] = true;
            q.push(i);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (w[u] == B) {
            cout << "YES\n";
            return 0;
        }

        int last_ch = w[u].back() - 'A';
        for (int v : starts_with[last_ch]) {
            if (!vis[v]) {
                vis[v] = true;
                q.push(v);
            }
        }
        starts_with[last_ch].clear();
    }

    cout << "NO\n";
    return 0;
}