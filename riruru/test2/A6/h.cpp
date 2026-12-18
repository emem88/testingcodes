#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S, C;
    if (!(cin >> S >> C)) return 0;

    int n;
    cin >> n;

    vector<bool> forbidden(10000, false);
    for (int i = 0; i < n; i++) {
        string bad;
        cin >> bad;
        forbidden[stoi(bad)] = true;
    }

    int start = stoi(S);
    int target = stoi(C);

    if (start == target) {
        cout << 0 << "\n";
        return 0;
    }

    if (forbidden[target]) {
        cout << -1 << "\n";
        return 0;
    }

    vector<int> dist(10000, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    const int pow10[4] = {1000, 100, 10, 1};

    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        for (int i = 0; i < 4; i++) {
            int d = (cur / pow10[i]) % 10;
            int base = cur - d * pow10[i];

            int inc_d = (d + 1) % 10;
            int dec_d = (d + 9) % 10;

            for (int nd : {inc_d, dec_d}) {
                int nxt = base + nd * pow10[i];
                if (!forbidden[nxt] && dist[nxt] == -1) {
                    dist[nxt] = dist[cur] + 1;
                    if (nxt == target) {
                        cout << dist[nxt] << "\n";
                        return 0;
                    }
                    q.push(nxt);
                }
            }
        }
    }

    cout << -1 << "\n";
    return 0;
}