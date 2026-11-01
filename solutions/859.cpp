#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 2010;
int n, m;
i64 d;
i64 p[MAXN], r[MAXN];
void solve() {
    cin >> n >> m >> d;
    for (int i = 1; i <= m; ++i) {
        cin >> p[i] >> r[i];
        r[i] += r[i - 1];
    }
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= m; ++j) {
            i64 u = p[i], v = p[j];
            if (u + v + 1 <= n) {
                int pos = upper_bound(p + 1, p + m + 1, u + v + 1) - p - 1;
                if (r[i] + r[j] > r[pos] + d) {
                    cout << "YES" << endl;
                    return;
                }
            } else {
                int pos = upper_bound(p + 1, p + m + 1, u + v + 1 - n) - p - 1;
                if (r[i] + r[j] > r[pos] + r[m] + d) {
                    cout << "YES" << endl;
                    return;
                }
            }
        }
    }
    cout << "NO" << endl;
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

