#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;

    if (m % 2 == 0) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                cout << (i - 1) * m + j << ' ';
            }
            cout << endl;
        }
    }
    else if (n % 2 == 0) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                cout << i + (j - 1) * n << ' ';
            }
            cout << endl;
        }
    }
    else {
        for (int i = 1; i <= n; ++i) {
            int offset = (i - 1) % m + 1;
            for (int j = offset; j <= m; ++j) {
                cout << (i - 1) * m + j << ' ';
            }
            for (int j = 1; j < offset; ++j) {
                cout << (i - 1) * m + j << ' ';
            }
            cout << endl;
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
