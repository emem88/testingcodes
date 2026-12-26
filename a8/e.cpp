#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<long long, long long>> tasks(n);
    for (int i = 0; i < n; i++) {
        long long s, e;
        cin >> s >> e;
        tasks[i] = {e, s};
    }

    sort(tasks.begin(), tasks.end());

    long long last_end = -1;
    vector<pair<long long, long long>> chosen;

    for (const auto& t : tasks) {
        long long e = t.first;
        long long s = t.second;
        if (s > last_end) {
            chosen.push_back({s, e});
            last_end = e;
        }
    }

    cout << chosen.size() << "\n";
    for (const auto& p : chosen) {
        cout << p.first << " " << p.second << "\n";
    }

    return 0;
}