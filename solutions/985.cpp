#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 10005;

int n;
i64 f[MAXN][MAXN];
pair<i64, i64> a[MAXN];

i64 p2(i64 x) {
    return x * x;
}

i64 dis(const pair<i64, i64> &x, const pair<i64, i64> &y) {
    return p2(x.first - y.first) + p2(x.second - y.second);
}

pair<i64, i64> operator-(const pair<i64, i64> &x, const pair<i64, i64> &y) {
    return {x.first - y.first, x.second - y.second};
}

i64 operator*(const pair<i64, i64> &x, const pair<i64, i64> &y) {
    return x.first * y.second - x.second * y.first;
}

bool chk(int i, int j) {
    pair<i64, i64> u = a[i + 1] - a[i];
    pair<i64, i64> v = a[j] - a[j - 1];
    if (u * v != 0) return true;
    return (a[j] - a[i]) * u != 0;
}

void solve() {
    cin >> n;
    i64 ans = 4e18;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i].first >> a[i].second;
        a[i + n] = a[i];
    }
    n <<= 1;
    for (int i = n; i >= 1; --i) {
        for (int j = i + 1; j <= n; ++j) {
            f[i][j] = max({dis(a[i], a[j]), f[i + 1][j], f[i][j - 1]});
        }
    }
    n >>= 1;
    for (int i = 1; i <= n; ++i) {
        for (int j = i + 2; j <= n + min(i - 2, 0LL); ++j) {
            if (chk(i, j) && chk(j, i + n)) {
                ans = min(ans, f[i][j] + f[j][i + n]);
            }
        }
    }
    cout << ans << endl;
    for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            f[i][j] = 0;
        }
    }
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
