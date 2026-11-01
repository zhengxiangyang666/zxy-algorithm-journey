#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 2010;
int n;
int a[MAXN][MAXN];
int dep[MAXN];
void solve() {
    cin >> n;

    for (int i = 1; i <= n; ++i) {
        for (int j = i; j <= n; ++j) {
            cin >> a[i][j];
            a[j][i] = a[i][j];
        }
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if ((a[i][j] ^ a[i][1] ^ a[1][j]) == j) {
                ++dep[i];
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if ((a[i][j] ^ a[i][1] ^ a[1][j]) == j && dep[i] == dep[j] + 1) {
                cout << j << ' ' << i << endl;
            }
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T = 1;
    while (T--) {
        solve();
    }
    return 0;
}
