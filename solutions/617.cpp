#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<i64>> a(n + 5, vector<i64>(m + 5));
    i64 mn = (1LL << 62);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            cin >> a[i][j];
            mn = min(mn, a[i][j]);
        }

    bool allSame = true;
    for (int i = 1; i <= n && allSame; i++)
        for (int j = 1; j <= m && allSame; j++)
            if (a[i][j] != a[1][1]) allSame = false;
    if (allSame) {
        cout << 0 << endl;
        return;
    }

    if (n == 1 || m == 1) {
        cout << -1 << endl;
        return;
    }

    if (a[1][1] != mn || a[n][m] != mn) {
        cout << -1 << endl;
        return;
    }

    i64 c = a[1][2] + a[2][1] - 2 * a[1][1];
    if (c < 0) {
        cout << -1 << endl;
        return;
    }
    i64 sum = c + a[1][1];
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            a[i][j] = sum - a[i][j];

    vector<vector<i64>> d(n + 5, vector<i64>(m + 5, 0));
    vector<vector<i64>> r(n + 5, vector<i64>(m + 5, 0));

    for (int j = 1; j < m; j++) {
        r[1][j] = a[1][j + 1];
        d[1][j] = a[1][j] - r[1][j];
        if (d[1][j] < 0) {
            cout << -1 << endl;
            return;
        }
    }
    r[1][m] = 0;
    d[1][m] = a[1][m];

    for (int i = 1; i < n; i++) {
        d[i][1] = a[i + 1][1];
        r[i][1] = a[i][1] - d[i][1];
        if (r[i][1] < 0) {
            cout << -1 << endl;
            return;
        }
    }
    d[n][1] = 0;
    r[n][1] = a[n][1];

    for (int i = 2; i <= n; i++) {
        for (int j = 2; j <= m; j++) {
            i64 cur = d[i - 1][j] + r[i][j - 1];
            if (cur != a[i][j]) {
                cout << -1 << endl;
                return;
            }
            if (i == n && j == m) continue;
            i64 curr = 0;
            if (j < m)
                curr = a[i][j + 1] - d[i - 1][j + 1];
            i64 curd = a[i][j] - curr;
            if (curr < 0 || curd < 0) {
                cout << -1 << endl;
                return;
            }
            d[i][j] = curd;
            r[i][j] = curr;
        }
    }
    cout << c << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
