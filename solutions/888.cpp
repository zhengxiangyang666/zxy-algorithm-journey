#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;
const int MOD = 1000000007;

int n, m;
int a[MAXN];
i64 f[MAXN][2];

void solve() {
    cin >> n >> m;

    i64 total = 1;
    i64 bad = n & 1;

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] != -1 && a[i] != 1) bad = 0;
        if (a[i] == -1) total = total * m % MOD;
    }

    f[0][1] = 1;

    for (int i = 1; i <= n; ++i) {
        if (a[i] == 1) {
            f[i][1] = f[i - 1][0];
            f[i][0] = 0;
        } else if (a[i] == -1) {
            f[i][1] = f[i - 1][0];
            f[i][0] = (f[i - 1][0] + f[i - 1][1]) * max(m - n + 1, 0) % MOD;
        } else {
            f[i][0] = (f[i - 1][0] + f[i - 1][1]) * (a[i] >= n) % MOD;
            f[i][1] = 0;
        }
    }

    bad = (bad + f[n][0]) % MOD;
    cout << (total - bad + MOD) % MOD << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
