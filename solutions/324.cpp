#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    string s1;
    vector<int>a(m + 1);
    for (int i = 1; i <= m; i++) {
        cin >> a[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    string s;
    cin >> s;
    vector<vector<ll>> a(n, vector<ll>(m));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> a[i][j];

    int x = 0, y = 0;
    for (char c : s) {
        if (c == 'D') {
            // 向下走，当前行不会再被访问，用行和确定 a[x][y]
            ll sum_row = 0;
            for (int j = 0; j < m; ++j) sum_row += a[x][j];
            a[x][y] = -sum_row;
            ++x;
        }
        else { // 'R'
            // 向右走，当前列不会再被访问，用列和确定 a[x][y]
            ll sum_col = 0;
            for (int i = 0; i < n; ++i) sum_col += a[i][y];
            a[x][y] = -sum_col;
            ++y;
        }
    }
    // 最后一个格子 (n-1, m-1) 同时属于最后一行和最后一列
    ll sum_last_row = 0;
    for (int j = 0; j < m; ++j) sum_last_row += a[n - 1][j];
    a[n - 1][m - 1] = -sum_last_row;

    // 输出
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cout << a[i][j] << " \n"[j == m - 1];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
