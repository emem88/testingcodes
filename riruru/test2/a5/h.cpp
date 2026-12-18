#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r, h;
    if (!(cin >> r >> h)) return 0;

    vector<string> g(r);
    for (int i = 0; i < r; i++) cin >> g[i];

    vector<vector<bool>> vis(r, vector<bool>(h, false));
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    int best = 0;

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < h; j++) {
            if (g[i][j] == '#' || vis[i][j]) continue;

            int diamonds = 0;
            queue<pair<int, int>> q;
            vis[i][j] = true;
            q.push({i, j});

            while (!q.empty()) {
                auto [cr, cc] = q.front();
                q.pop();
                if (g[cr][cc] == 'D') diamonds++;

                for (int d = 0; d < 4; d++) {
                    int nr = cr + dr[d];
                    int nc = cc + dc[d];
                    if (nr >= 0 && nr < r && nc >= 0 && nc < h &&
                        !vis[nr][nc] && g[nr][nc] != '#') {
                        vis[nr][nc] = true;
                        q.push({nr, nc});
                    }
                }
            }

            best = max(best, diamonds);
        }
    }

    cout << best << '\n';
    return 0;
}