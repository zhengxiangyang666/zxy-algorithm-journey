#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
i64 a[MAXN];
int g[MAXN << 2];
int tau[MAXN];
int n, q;

int gcd(int x, int y) { return y ? gcd(y, x % y) : x; }

void up(int i) { g[i] = gcd(g[i << 1], g[i << 1 | 1]); }

void build(int l, int r, int i) {
    if (l == r) { g[i] = (a[l] < a[l + 1]) ? l : 0; return; }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void change(int pos, int l, int r, int i) {
    if (l == r) { g[i] = (a[l] < a[l + 1]) ? l : 0; return; }
    int mid = (l + r) >> 1;
    if (pos <= mid) change(pos, l, mid, i << 1);
    else change(pos, mid + 1, r, i << 1 | 1);
    up(i);
}

void solve() {
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> a[i];
    if (n == 1) {
        cout << 1 << '\n';
        while (q--) { int p, v; cin >> p >> v; cout << 1 << '\n'; }
        return;
    }
    build(1, n - 1, 1);
    int root = g[1];
    cout << (root ? tau[root] : n) << '\n';
    while (q--) {
        int p, v; cin >> p >> v;
        a[p] = v;
        if (p - 1 >= 1) change(p - 1, 1, n - 1, 1);
        if (p <= n - 1) change(p, 1, n - 1, 1);
        root = g[1];
        cout << (root ? tau[root] : n) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int i = 1; i < MAXN; i++)
        for (int j = i; j < MAXN; j += i) tau[j]++;
    int T; cin >> T;
    while (T--) solve();
    return 0;
}
