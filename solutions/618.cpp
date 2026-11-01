#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int getMex(int a, int b, int c) {
    bool vis[4] = {};
    if (a < 3) vis[a] = true;
    if (b < 3) vis[b] = true;
    if (c < 3) vis[c] = true;
    int m = 0;
    while (vis[m]) ++m;
    return m;
}

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<int> b(n);
    for (int i = 0; i < n; ++i)
        b[i] = getMex(a[i], a[(i + 1) % n], a[(i + n - 1) % n]);

    if (k % 2 == 0) {
        vector<int> c(n);
        for (int i = 0; i < n; ++i)
            c[i] = getMex(b[i], b[(i + 1) % n], b[(i + n - 1) % n]);
        b = c;
    }

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << b[i];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
