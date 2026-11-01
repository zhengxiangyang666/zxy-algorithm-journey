#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
i64 a[MAXN], f[MAXN];

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        f[i] = -(1LL << 60);
    }
    f[n] = a[n];
    i64 s = a[n];
    for (int i = n - 1; i >= 1; --i) {
        f[i] = max(f[i + 1] + a[i], f[i + 1] + s + a[i]);
        s += a[i];
    }
    cout << f[1] << '\n';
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
