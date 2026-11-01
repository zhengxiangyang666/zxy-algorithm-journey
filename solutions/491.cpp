#include <bits/stdc++.h>
uuing namespace std;
using i64 = long long;
void solve() {
    int n, q;
    cin >> n >> q;
    vector<i64> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<i64> b(n + 1, 0);
    for (int i = 1; i < n; ++i) if (a[i] < a[i + 1]) b[i] = 1;
    int m = n - 1;
    vector<i64> f(m + 2, 0);
    for (int i = 1; i <= m; ++i) if (b[i] && (i == 1 || !b[i - 1])) f[i] = 1;
    vector<i64> sum(m + 2, 0), sumf(m + 2, 0);
    for (int i = 1; i <= m; ++i) {
        sum[i] = b[i] + sum[i - 1];
        sumf[i] = f[i] + sumf[i - 1];
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        if (l == r) { cout << 1 << endl; continue; }
        --r;  //因为b[i]的关系是和后一位的所以r需要--
        i64 ans = 1 + (sum[r] - sum[l - 1]) + (sumf[r] - sumf[l - 1]);
        if (b[r] == 0) ++ans;//如果区间末尾是一段没有结束的0那么这一段就没有被+1需要特判
        if (f[l] == 1) --ans; //和ans中的+1重复算了
        cout << ans << endl;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
