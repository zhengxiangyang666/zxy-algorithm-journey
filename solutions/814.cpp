#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n;
i64 a[MAXN], dp[MAXN], bit[MAXN];
vector<int> reach[MAXN];

void update(int x, i64 k) {
    while (x <= n) {
        bit[x] = max(bit[x], k);
        x += x & -x;
    }
}

i64 query(int x) {
    i64 res = 0;
    while (x) {
        res = max(res, bit[x]);
        x -= x & -x;
    }
    return res;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    for (int i = 1; i <= n; ++i) {
        dp[i] = a[i];
        reach[i].clear();
    }
    for (int i = 1; i <= n; ++i) bit[i] = 0;

    for (int i = 1; i <= n; ++i) {
        for (int v : reach[i]) {
            update(v, dp[v]);
        }
        int pos = i - a[i] - 1;
        if (pos >= 0) dp[i] += query(pos);
        if (i + a[i] + 1 <= n) {
            reach[i + a[i] + 1].push_back(i);
        }
    }

    i64 ans = 0;
    for (int i = 1; i <= n; ++i) ans = max(ans, dp[i]);
    cout << ans << endl;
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
