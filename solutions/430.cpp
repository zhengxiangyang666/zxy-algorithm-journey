#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1), b(m + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= m; ++i) cin >> b[i];

    sort(b.begin() + 1, b.end(), greater<int>());

    vector<int> c(n + m + 1);
    int p = 1, q = 1;
    for (int i = 1; i <= n + m; ++i) {
        if (p > n || (q <= m && b[q] > a[p])) {
            c[i] = b[q++];
        } else {
            c[i] = a[p++];
        }
    }

    for (int i = 1; i <= n + m; ++i) {
        cout << c[i] << (i == n + m ? endl : ' ');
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
