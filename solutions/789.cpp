#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXK = 500;
const i64 INF = (i64)4e18;

int n;
int a[MAXN], s[MAXN];
i64 f[MAXN][MAXK];
int ans;

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    reverse(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i) s[i] = s[i - 1] + a[i];
    for (int i = 0; i <= n; ++i) f[i][0] = INF;
    f[0][0] = INF;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j * (j + 1) / 2 <= i; ++j) {
            int sum = s[i] - s[i - j];
            if (f[i - j][j - 1] > sum) {
                f[i][j] = max(f[i - 1][j], (i64)sum);
            } else {
                f[i][j] = f[i - 1][j];
            }
        }
    }

    ans = 0;
    for (int i = 1; i * (i + 1) / 2 <= n; ++i) {
        if (f[n][i]) ans = i;
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
