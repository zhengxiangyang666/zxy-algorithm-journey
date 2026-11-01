#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(m);
    for (int i = 0; i < m; ++i) cin >> a[i];
    sort(a.begin(), a.end());

    vector<vector<int>> ans(n, vector<int>(6));
    int k = n / 2;
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < 6; ++j) {
            if (j % 2 == 0) {
                ans[i][j] = a[i];
                ans[i + k][j] = a[m - 1 - i];
            } else {
                ans[i][j] = a[m - 1 - i];
                ans[i + k][j] = a[i];
            }
        }
    }
    if (n % 2) {
        int i = 2 * k;
        for (int j = 0; j < 6; ++j) {
            ans[i][j] = (j % 2 == 0) ? a[k] : a[m - 1 - k];
        }
    }

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < 6; ++j)
            cout << ans[i][j] << " \n"[j == 5];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while (t--) solve();
}
