#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n), b(n), c(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];
    for (int i = 0; i < n; ++i) cin >> c[i];

    i64 tot = 0;
    for (i64 x : a) tot += x;
    i64 need = (tot + 2) / 3;

    vector<i64> pa(n + 1), pb(n + 1), pc(n + 1);
    for (int i = 0; i < n; ++i) {
        pa[i + 1] = pa[i] + a[i];
        pb[i + 1] = pb[i] + b[i];
        pc[i + 1] = pc[i] + c[i];
    }

    vector<vector<i64>> pref = {pa, pb, pc};

    int orders[6][3] = {
        {0, 1, 2}, {0, 2, 1},
        {1, 0, 2}, {1, 2, 0},
        {2, 0, 1}, {2, 1, 0}
    };

    for (auto &ord : orders) {
        int cur = 0;
        bool ok = true;
        for (int idx : ord) {
            auto it = lower_bound(pref[idx].begin() + cur + 1, pref[idx].end(), pref[idx][cur] + need);
            if (it == pref[idx].end()) {
                ok = false;
                break;
            }
            cur = it - pref[idx].begin();
            if (cur > n) {
                ok = false;
                break;
            }
        }
        if (ok) {
            cout << "Yes" << endl;
            return;
        }
    }

    cout << "No" << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
