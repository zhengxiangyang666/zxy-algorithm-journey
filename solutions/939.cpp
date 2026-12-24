#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 1005;

i64 h[N][N];

void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) cin >> h[i][j];

    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        i64 now = 0;
        for (int j = m; j >= 1; --j) {
            if (h[i][j] + now > 0) {
                h[i][j] += now;
                now = 0;
                if (i < n) h[i + 1][j] += h[i][j];
                else ans += h[i][j];
            } else {
                now += h[i][j];
            }
        }
        if (now < 0) ans -= now;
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
