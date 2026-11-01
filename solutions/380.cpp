#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 1e9 + 7;
const int MAXN = 300005;
i64 f[MAXN];

void init() {
    f[0] = f[1] = 1;
    for (int i = 2; i < MAXN; ++i) {
        f[i] = (f[i - 1] + 2LL * (i - 1) * f[i - 2]) % MOD;
    }
}

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        int x, y;
        cin >> x >> y;
        if (x == y) --n;
        else n -= 2;
    }
    cout << f[n] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
