#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
int a[MAXN], pre[MAXN], suf[MAXN];

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    pre[0] = 0;
    for (int i = 1; i <= n; ++i) {
        pre[i] = max(pre[i - 1], a[i] + n - i);
    }

    suf[n + 1] = 0;
    for (int i = n; i >= 1; --i) {
        suf[i] = max(suf[i + 1], a[i] + i - 1);
    }

    int ans = INT_MAX;
    for (int i = 1; i <= n; ++i) {
        ans = min(ans, max({a[i], pre[i - 1], suf[i + 1]}));
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
