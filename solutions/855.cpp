#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    string c1, c2;
    cin >> n >> c1 >> c2;

    vector<int> vis(n + 1, 0);
    vector<pair<string, int>> ans;

    char cur = 0;
    while (true) {
        for (int i = 1; i <= n; ++i) {
            if (c1[i - 1] == c2[i - 1]) vis[i] = 1;
            if (vis[i]) continue;
            if (c1[i - 1] == '-') {
                ans.push_back({"DRIVE", i});
                ans.push_back({"PICKUP", 0});
                cur = c2[i - 1];
                vis[i] = 1;
                c2[i - 1] = '-';
                break;
            }
        }
        if (!cur) break;

        while (cur) {
            int fl1 = 0, fl2 = 0, fl3 = 0;
            for (int i = 1; i <= n; ++i) {
                if (c1[i - 1] == c2[i - 1]) vis[i] = 1;
                if (vis[i]) continue;
                if (c1[i - 1] == '-') fl3 = i;
                if (c1[i - 1] != cur) continue;
                if (c2[i - 1] == '-') fl2 = i;
                else fl1 = i;
            }
            int x = (fl1 ? fl1 : (fl2 ? fl2 : fl3));
            if (!x) { cur = 0; break; }
            ans.push_back({"DRIVE", x});
            ans.push_back({"DROPOFF", 0});
            vis[x] = 1;
            if (c2[x - 1] == '-') { cur = 0; break; }
            cur = c2[x - 1];
            ans.push_back({"PICKUP", 0});
        }
    }

    cout << ans.size() << endl;
    for (auto &p : ans) {
        cout << p.first;
        if (p.second) cout << ' ' << p.second;
        cout << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
