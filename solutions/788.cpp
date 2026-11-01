#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 4000005;

int n, mod;
int f[MAXN], sum[MAXN];

void solve() {
    cin >> n >> mod;

    f[n] = 1;
    sum[n] = 1;

    for (int i = n - 1; i >= 1; --i) {
        i64 val = sum[i + 1];

        for (int z = 2; 1LL * i * z <= n; ++z) {
            int L = i * z;
            int R = min(n, (i + 1) * z - 1);
            val += sum[L] - sum[R + 1];
        }

        val = (val + mod) % mod;
        f[i] = (int)val;

        sum[i] = sum[i + 1] + f[i];
        if (sum[i] >= mod) sum[i] -= mod;
    }

    cout << f[1] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
