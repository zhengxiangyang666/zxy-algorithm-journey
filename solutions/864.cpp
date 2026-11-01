#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;
const i64 INF = 4e18;

int n;
i64 a[MAXN];

void solve() {
    cin >> n;
    i64 mx = -INF, mn = INF, mxl = -INF, mnl = INF, cur = -INF;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] & 1) {
            mx = max(mx, a[i]);
            mn = min(mn, a[i]);
        } else {
            mxl = max(mxl, a[i]);
            mnl = min(mnl, a[i]);
        }
    }
    for (int i = 1; i <= n; ++i) {
        i64 x = a[i];
        if (x & 1) {
            if (x <= mnl && cur > x) {
                cout << "NO" << endl;
                return;
            }
            if (x >= mxl) {
                cur = max(cur, x);
            }
        }
    }
    cur = -INF;
    for (int i = 1; i <= n; ++i) {
        i64 x = a[i];
        if (x & 1) {
            continue;
        }
        if (x <= mn && cur > x) {
            cout << "NO" << endl;
            return;
        }
        if (x >= mx) {
            cur = max(cur, x);
        }
    }
    cout << "YES" << endl;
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
