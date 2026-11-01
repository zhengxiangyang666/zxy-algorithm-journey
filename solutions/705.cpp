#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const i64 INF = (i64)1e18 + 7;

bool cmp(i64 a, i64 b) {
    return a > b;
}

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<i64> a(k + 1);
    for (int i = 1; i <= k; ++i) cin >> a[i];
    sort(a.begin() + 1, a.end(), cmp);

    bool ans1 = true, ans2 = true;
    i64 ans = 0;
    bool flag = false;

    for (int i = 1; i <= k; ++i) {
        if (a[i] / m < 2) break;
        ans += a[i] / m;
        if (a[i] / m > 2) flag = true;
    }
    if (ans < n) ans1 = false;
    else if (((ans - n) & 1) && !flag) ans1 = false;

    flag = false;
    ans = 0;
    for (int i = 1; i <= k; ++i) {
        if (a[i] / n < 2) break;
        ans += a[i] / n;
        if (a[i] / n > 2) flag = true;
    }
    if (ans < m) ans2 = false;
    else if (((ans - m) & 1) && !flag) ans2 = false;

    if (ans1 || ans2) cout << "Yes" << endl;
    else cout << "No" << endl;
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
