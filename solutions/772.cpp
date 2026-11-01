#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 414514;

int fa[MAXN];

int find(int x) {
    if (fa[x] == x) return x;
    return fa[x] = find(fa[x]);
}

void solve() {
    int n, m, q;
    cin >> n >> m >> q;

    for (int i = 1; i <= n + m; ++i) fa[i] = i;

    int ans = n + m - 1;
    while (q--) {
        int x, y;
        cin >> x >> y;
        int fx = find(x);
        int fy = find(y + n);
        if (fx == fy) continue;
        fa[fy] = fx;
        --ans;
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
