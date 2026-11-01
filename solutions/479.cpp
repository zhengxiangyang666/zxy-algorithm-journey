#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 mod = 1e9 + 7;
const int N = 4e5 + 5;
i64 ksm(i64 a, i64 b) {
    i64 res = 1;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

void solve() {
    int n, m;
    cin >> n >> m;
    vector<i64> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    sort(a.begin() + 1, a.end());

    map<i64, i64> ma, tim;
    i64 ans = 0;
    int p = 1;

    for (int i = 1; i <= n; ++i) {
        if (i == n || a[i + 1] - a[i] > 1) {
            if (a[i] - a[p] >= m - 1) {
                for (int j = p; j <= i; ++j) ma[a[j]]++;
                tim[a[p] - 1] = 1;
                for (i64 x = a[p]; x <= a[i]; ++x) {
                    tim[x] = ma[x] * tim[x - 1] % mod;
                }
                for (i64 l = a[p], r = a[p] + m - 1; r <= a[i]; ++l, ++r) {
                    ans = (ans + tim[r] * ksm(tim[l - 1], mod - 2)) % mod;
                }
            }
            p = i + 1;
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
