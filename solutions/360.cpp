#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<i64>> h(n, vector<i64>(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> h[i][j];

    vector<vector<int>> type(n, vector<int>(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> type[i][j];

    i64 diff = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            if (type[i][j] == 1) diff += h[i][j];
            else diff -= h[i][j];
        }

    if (n < k || m < k) {
        cout << (diff == 0 ? "YES" : "NO") << endl;
        return;
    }

    vector<vector<int>> pref(n, vector<int>(m, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int val = type[i][j];
            if (i > 0) val += pref[i - 1][j];
            if (j > 0) val += pref[i][j - 1];
            if (i > 0 && j > 0) val -= pref[i - 1][j - 1];
            pref[i][j] = val;
        }
    }

    i64 g = 0;
    bool hasNonZero = false;

    for (int i = 0; i + k <= n; ++i) {
        for (int j = 0; j + k <= m; ++j) {
            int snow = pref[i + k - 1][j + k - 1];
            if (i > 0) snow -= pref[i - 1][j + k - 1];
            if (j > 0) snow -= pref[i + k - 1][j - 1];
            if (i > 0 && j > 0) snow += pref[i - 1][j - 1];

            int d = 2 * snow - k * k;
            if (d != 0) {
                hasNonZero = true;
                g = gcd(g, (i64)abs(d));
            }
        }
    }

    if (!hasNonZero) {
        cout << (diff == 0 ? "YES" : "NO") << endl;
    } else {
        cout << (diff % g == 0 ? "YES" : "NO") << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
