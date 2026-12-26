#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<pair<long long, long long>> tasks(n);
    for (int i = 0; i < n; i++) {
        long long s, e;
        cin >> s >> e;
        tasks[i] = {e, s};
    }

    sort(tasks.begin(), tasks.end());

    vector<long long> person_end(m, -1);
    int completed = 0;

    for (const auto& t : tasks) {
        long long e = t.first;
        long long s = t.second;

        int best_person = -1;
        long long best_end = -2;

        for (int p = 0; p < m; p++) {
            if (person_end[p] < s && person_end[p] > best_end) {
                best_end = person_end[p];
                best_person = p;
            }
        }

        if (best_person != -1) {
            person_end[best_person] = e;
            completed++;
        }
    }

    cout << completed << "\n";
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