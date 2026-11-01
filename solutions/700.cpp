#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;

void solve() {
    int n;
    cin >> n;
    vector<int> cnt(n + 1, 0);
    int mx = 0, p = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        cnt[x]++;
    }
    for (int i = 1; i <= n; ++i) {
        if (cnt[i] > mx) {
            mx = cnt[i];
            p = i;
        }
    }

    i64 ans = mx;
    for (int i = 1; i <= n; ++i) {
        if (i != p) ans = ans * (cnt[i] + 1) % MOD;
    }

    vector<i64> f(n + 1, 0);
    f[0] = 1;
    for (int i = 1; i <= n; ++i) {
        if (i == p) continue;
        for (int j = n - mx; j >= 0; --j) {
            f[j + cnt[i]] = (f[j + cnt[i]] + f[j] * cnt[i]) % MOD;
        }
    }

    for (int i = mx; i <= n - mx; ++i) {
        ans = (ans + f[i]) % MOD;
    }

    cout << ans << endl;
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
