#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> words(n);
    vector<bool> present(26, false);
    int present_count = 0;

    for (int i = 0; i < n; i++) {
        cin >> words[i];
        for (char c : words[i]) {
            int idx = c - 'a';
            if (!present[idx]) {
                present[idx] = true;
                present_count++;
            }
        }
    }

    vector<vector<int>> adj(26);
    vector<vector<bool>> has_edge(26, vector<bool>(26, false));
    vector<int> in_deg(26, 0);

    for (int i = 0; i + 1 < n; i++) {
        const string& s1 = words[i];
        const string& s2 = words[i + 1];
        int len = min(s1.size(), s2.size());
        bool diff_found = false;

        for (int k = 0; k < len; k++) {
            if (s1[k] != s2[k]) {
                int u = s1[k] - 'a';
                int v = s2[k] - 'a';
                if (!has_edge[u][v]) {
                    has_edge[u][v] = true;
                    adj[u].push_back(v);
                    in_deg[v]++;
                }
                diff_found = true;
                break;
            }
        }

        if (!diff_found && s1.size() > s2.size()) {
            cout << -1 << "\n";
            return 0;
        }
    }

    priority_queue<int, vector<int>, greater<int>> pq;
    for (int c = 0; c < 26; c++) {
        if (present[c] && in_deg[c] == 0) {
            pq.push(c);
        }
    }

    string order;
    order.reserve(present_count);

    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();
        order.push_back(char('a' + u));

        for (int v : adj[u]) {
            if (--in_deg[v] == 0) {
                pq.push(v);
            }
        }
    }

    if ((int)order.size() != present_count) {
        cout << -1 << "\n";
    } else {
        cout << order << "\n";
    }

    return 0;
}