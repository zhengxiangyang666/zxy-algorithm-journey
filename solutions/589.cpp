#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;

i64 count_mod(i64 L, i64 R, int r) {
    if (L > R) return 0;
    auto f = [&](i64 x) -> i64 {
        if (x < r) return 0;
        return (x - r) / 4 + 1;
    };
    return f(R) - f(L - 1);
}

void solve() {
    i64 n, x;
    cin >> n >> x;

    i64 L1 = count_mod(0, x - 1, 1);
    i64 L0 = count_mod(0, x - 1, 3) + 1;
    i64 R1 = count_mod(x, n, 1);
    i64 R0 = count_mod(x, n, 3);

    i64 ans = (L0 % MOD) * (R0 % MOD) % MOD;
    ans = (ans + (L1 % MOD) * (R1 % MOD)) % MOD;
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
