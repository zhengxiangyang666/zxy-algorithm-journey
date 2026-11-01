#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    vector<vector<int>> group(k);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        int r = a[i] % k;
        group[r].push_back(a[i]);
    }

    int pos = 0;
    int cnt = 0;
    for (int i = 0; i < k; i++) {
        int sum = (int)group[i].size();
        if (sum % 2 == 1) {
            cnt++;
            pos = i;
        }
    }

    if (n & 1) {
        if (cnt != 1) {
            cout << -1 << endl;
            return;
        }
        i64 ans = 0;

        for (int i = 0; i < k; i++) {
            if (i == pos) continue;
            auto &v = group[i];
            sort(v.begin(), v.end());
            for (int j = 0; j < (int)v.size(); j += 2) {
                ans += (v[j + 1] - v[j]) / k;
            }
        }

        auto &v = group[pos];
        sort(v.begin(), v.end());
        int m = (int)v.size();

        vector<i64> prefix(m + 2, 0), sufix(m + 2, 0);

        for (int i = 2; i <= m; i++) {
            if (i % 2 == 0)
                prefix[i] = prefix[i - 2] + (v[i - 1] - v[i - 2]) / k;
            else
                prefix[i] = prefix[i - 1];
        }

        for (int i = m - 2; i >= 0; i--) {
            sufix[i] = (v[i + 1] - v[i]) / k + sufix[i + 2];
        }

        i64 best = (i64)1e18;
        for (int i = 0; i < m; i++) {
            i64 cost;
            if (i % 2 == 0) {
                cost = prefix[i] + sufix[i + 1];
            } else {
                cost = prefix[i - 1] + (v[i + 1] - v[i - 1]) / k + sufix[i + 2];
            }
            best = min(best, cost);
        }
        ans += best;
        cout << ans << endl;
    } else {
        if (cnt != 0) {
            cout << -1 << endl;
            return;
        }
        i64 ans = 0;
        for (int i = 0; i < k; i++) {
            auto &v = group[i];
            sort(v.begin(), v.end());
            for (int j = 0; j < (int)v.size(); j += 2) {
                ans += (v[j + 1] - v[j]) / k;
            }
        }
        cout << ans << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }

    return 0;
}
