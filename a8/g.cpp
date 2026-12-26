#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<long long, long long>> tasks(n);
    for (int i = 0; i < n; i++) {
        long long a, d;
        cin >> a >> d;
        tasks[i] = {a, d};
    }

    sort(tasks.begin(), tasks.end());

    long long current_time = 0;
    long long total_reward = 0;

    for (const auto& t : tasks) {
        long long a = t.first;
        long long d = t.second;
        current_time += a;
        total_reward += d - current_time;
    }

    cout << total_reward << "\n";

    return 0;
}