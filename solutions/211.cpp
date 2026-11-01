#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

void solve() {
    int n, m, k;
    cin >> n >> m >> k;

    vector<int> robot(n);
    for (int i = 0; i < n; ++i) cin >> robot[i];

    vector<int> spike(m);
    for (int i = 0; i < m; ++i) cin >> spike[i];

    string order;
    cin >> order;

    sort(spike.begin(), spike.end());

    map<int, vector<int>> death_at;
    vector<bool> dead(n, false);

    // 预处理死亡位移
    for (int i = 0; i < n; ++i) {
        auto it = lower_bound(spike.begin(), spike.end(), robot[i]);
        // 右边最近的尖刺
        if (it != spike.end()) {
            int dist = *it - robot[i];
            death_at[dist].push_back(i);
        }
        // 左边最近的尖刺
        if (it != spike.begin()) {
            int dist = robot[i] - *(it - 1);
            death_at[-dist].push_back(i);
        }
    }

    int cur = 0;
    int alive = n;
    for (char c : order) {
        if (c == 'L') cur--;
        else cur++;

        if (death_at.count(cur)) {
            for (int idx : death_at[cur]) {
                if (!dead[idx]) {
                    dead[idx] = true;
                    alive--;
                }
            }
            death_at.erase(cur);
        }
        cout << alive << ' ';
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
