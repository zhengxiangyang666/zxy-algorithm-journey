#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int j = 0; j < m; ++j) cin >> b[j];

    vector<int> vj;
    for (int j = 0; j + 1 < m; ++j)
        if ((b[j] ^ b[j + 1]) == 1) vj.push_back(b[j]);

    vector<vector<int>> gi(31);
    for (int i = 0; i + 1 < n; ++i) {
        int A = a[i] ^ a[i + 1];
        int w = A + 2;
        if (w < 4 || (w & (w - 1)) != 0) continue;
        int t = 0, x = w;
        while (x > 1) { x >>= 1; ++t; }
        gi[t].push_back(a[i]);
    }

    i64 ans = 0;
    for (int t = 2; t <= 30; ++t) {
        if (gi[t].empty()) continue;
        i64 mod = 1LL << t, need = (1LL << (t - 1)) - 2;
        unordered_map<i64, int> mp;
        mp.reserve(vj.size() * 2 + 1);
        for (int x : vj) ++mp[x & (mod - 1)];
        for (int u : gi[t]) ans += mp[((i64)u & (mod - 1)) ^ need];
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
