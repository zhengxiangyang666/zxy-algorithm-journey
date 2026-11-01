#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXLOG = 20;

int n, m;
int a[MAXN];
int st[MAXN][MAXLOG];

int log2(int x) {
    int res = -1;
    while (x) {
        x >>= 1;
        ++res;
    }
    return res;
}

void build() {
    for (int i = 1; i <= m; ++i) st[i][0] = a[i];
    for (int j = 1; (1 << j) <= m; ++j) {
        for (int i = 1; i + (1 << j) - 1 <= m; ++i) {
            st[i][j] = max(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
        }
    }
}

int ask(int l, int r) {
    if (l > r) swap(l, r);
    int len = r - l + 1;
    int k = log2(len);
    return max(st[l][k], st[r - (1 << k) + 1][k]);
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) cin >> a[i];

    build();

    int q;
    cin >> q;
    while (q--) {
        int sx, sy, tx, ty, k;
        cin >> sx >> sy >> tx >> ty >> k;

        if (abs(tx - sx) % k != 0 || abs(ty - sy) % k != 0) {
            cout << "NO" << endl;
            continue;
        }

        if (sx <= a[sy] || tx <= a[ty]) {
            cout << "NO" << endl;
            continue;
        }

        int l = min(sy, ty), r = max(sy, ty);
        int H = ask(l, r);
        int rmax = n - ((n - sx) % k);

        if (rmax > H) cout << "YES" << endl;
        else cout << "NO" << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
