#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 105;
const int MAXSUM = 10005;

int n;
int a[MAXN], b[MAXN];
int f[MAXN][MAXN][MAXSUM];
double ans[MAXN];

void solve() {
    cin >> n;
    int sum = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> b[i] >> a[i];
        sum += a[i];
    }

    memset(f, -0x3f, sizeof(f));
    for (int i = 0; i <= n; ++i) f[i][0][0] = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= i; ++j) {
            for (int k = 0; k <= MAXSUM; ++k) {
                f[i][j][k] = f[i - 1][j][k];
                if (k >= b[i]) {
                    f[i][j][k] = max(f[i][j][k], f[i - 1][j - 1][k - b[i]] + a[i]);
                }
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        for (int k = 0; k <= MAXSUM; ++k) {
            ans[i] = max(ans[i], min(1.0 * k, 1.0 * (sum + f[n][i][k]) / 2));
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << fixed << setprecision(11) << ans[i] << ' ';
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
