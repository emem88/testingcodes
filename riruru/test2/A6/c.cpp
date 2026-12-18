#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;

    if (x1 == x2 && y1 == y2) {
        cout << 0 << "\n";
        return 0;
    }

    // 1-indexed distance grid initialized to -1 (unvisited)
    vector<vector<int>> dist(n + 1, vector<int>(n + 1, -1));

    const int dx[8] = {-2, -2, -1, -1,  1, 1,  2, 2};
    const int dy[8] = {-1,  1, -2,  2, -2, 2, -1, 1};

    queue<pair<int, int>> q;
    q.push({x1, y1});
    dist[x1][y1] = 0;

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (int i = 0; i < 8; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 1 && nx <= n && ny >= 1 && ny <= n && dist[nx][ny] == -1) {
                dist[nx][ny] = dist[x][y] + 1;
                if (nx == x2 && ny == y2) {
                    cout << dist[nx][ny] << "\n";
                    return 0;
                }
                q.push({nx, ny});
            }
        }
    }

    cout << -1 << "\n";
    return 0;
}