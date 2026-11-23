#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n, m;
int ans[MAXN];

int id(int x, int y) {
    return (x - 1) * m + y - 1;
}

void solve() {
    cin >> n >> m;
    int rev = 0;
    if (n < m) {
        swap(n, m);
        rev = 1;
    }

    if (m == 1 && n <= 4) {
        cout << "No" << endl;
        return;
    }
    if (m == 2 && n == 2) {
        cout << "No" << endl;
        return;
    }

    cout << "Yes" << endl;
    int cnt1 = n * m / 2, cnt2 = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if ((i + j) & 1) ans[id(i, j)] = cnt2++;
            else ans[id(i, j)] = cnt1++;
        }
    }

    if (rev) {
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                cout << ans[id(j, i)] << " ";
            }
            cout << endl;
        }
    } else {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                cout << ans[id(i, j)] << " ";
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
