#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

vector<int> p, sz;

int find(int x) {
    return p[x] == x ? x : p[x] = find(p[x]);
}

void solve() {
    int n;
    cin >> n;

    p.resize(n + 1);
    sz.assign(n + 1, 1);
    vector<int> a(n + 1), b(n + 1);

    for (int i = 1; i <= n; ++i) {
        p[i] = i;
        sz[i] = 1;
        cin >> a[i];
    }
    for (int i = 1; i <= n; ++i) cin >> b[i];

    for (int i = 1; i <= n; ++i) {
        int x = find(a[i]), y = find(b[i]);
        if (x != y) {
            p[x] = y;
            sz[y] += sz[x];
            sz[x] = 0;
        }
    }

    int cnt = 0;
    for (int i = 1; i <= n; ++i) {
        if (sz[i] > 1) cnt += sz[i] / 2;
    }

    i64 ans = 2LL * (n - cnt) * cnt;
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
