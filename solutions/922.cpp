#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MOD = 1000000007;

i64 fac[MAXN];
int n;
i64 mx;
vector<i64> b;

void init() {
    fac[0] = 1;
    for (int i = 1; i < MAXN; ++i)
        fac[i] = fac[i - 1] * i % MOD;
}

bool check(i64 a) {
    int t = (n - 2) / 2;
    int q = t + (n & 1);
    i64 D = mx - a;

    map<i64, bool> vis;
    for (i64 x : b) vis[x] = true;
    vis[0] = false;
    vis[mx] = false;

    for (int i = 1; i <= t; ++i) {
        i64 x = (i64)i * D;
        if (!vis[x]) return false;
        vis[x] = false;
    }

    for (int i = 1; i <= q; ++i) {
        i64 x = mx - (i64)i * D;
        if (!vis[x]) return false;
        vis[x] = false;
    }

    return true;
}

void solve() {
    cin >> n;
    b.resize(n);

    i64 sum = 0;
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
        sum += b[i];
    }

    sort(b.begin(), b.end());
    mx = b[n - 1];

    int t = (n - 2) / 2;
    i64 ways = fac[t + 1] * fac[t - 1 + (n & 1)] % MOD;
    i64 ans = 0;

    if (n & 1) {
        if (check((sum - mx) / (t + 1)))
            ans = ways;
    } else {
        i64 mx2 = b[n - 2];
        if (check(mx2))
            ans += ways;
        if (mx2 % t == 0 && check(mx - mx2 / t))
            ans += ways;
    }

    cout << ans % MOD << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();

    int T;
    cin >> T;
    while (T--) solve();

    return 0;
}
