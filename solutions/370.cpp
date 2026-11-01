#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n), ans(n);
    map<int, vector<int>> mp;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        mp[a[i] >> 2].push_back(i);
    }
    for (auto &x : mp) {
        auto &idx = x.second;
        vector<int> i, pos;
        for (int p : idx) {
            i.push_back(p);
            pos.push_back(a[p]);
        }
        sort(i.begin(), i.end());
        sort(pos.begin(), pos.end());
        for (int j = 0; j < (int)idx.size(); ++j) { 
            ans[idx[j]] = pos[j];
        }
    }
    for (int i = 0; i < n; ++i) {
        cout << ans[i] << (i == n - 1 ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
