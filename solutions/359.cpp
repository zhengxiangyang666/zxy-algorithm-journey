#include <bits/stdc++.h>
using namespace std;

int find_first(const vector<long long>& pref, int start, long long need) {
    long long base = pref[start - 1];
    auto it = lower_bound(pref.begin() + start, pref.end(), base + need);
    if (it == pref.end()) return -1;
    return it - pref.begin();
}

void solve() {
    int n;
    cin >> n;
    vector<long long> a(n + 1), b(n + 1), c(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];
    for (int i = 1; i <= n; ++i) cin >> c[i];

    long long tot = accumulate(a.begin() + 1, a.end(), 0LL);
    long long target = (tot + 2) / 3; // ceil(tot/3)

    vector<long long> preA(n + 1), preB(n + 1), preC(n + 1);
    for (int i = 1; i <= n; ++i) {
        preA[i] = preA[i - 1] + a[i];
        preB[i] = preB[i - 1] + b[i];
        preC[i] = preC[i - 1] + c[i];
    }

    vector<vector<long long>> prefs = {preA, preB, preC};

    int orders[6][3] = {
        {0, 1, 2},
        {0, 2, 1},
        {1, 0, 2},
        {1, 2, 0},
        {2, 0, 1},
        {2, 1, 0}
    };

    for (int k = 0; k < 6; ++k) {
        int start = 1;
        vector<pair<int, int>> ans(3);
        bool ok = true;

        for (int i = 0; i < 3; ++i) {
            int who = orders[k][i];
            int pos = find_first(prefs[who], start, target);
            if (pos == -1) {
                ok = false;
                break;
            }
            ans[who] = {start, pos};
            start = pos + 1;
        }

        if (ok) {
            // 直接输出三个人的区间，顺序为 Alice, Bob, Charlie
            for (int i = 0; i < 3; ++i) {
                cout << ans[i].first << " " << ans[i].second << "\n";
            }
            return;
        }
    }

    // 所有排列都失败
    cout << "-1\n";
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
