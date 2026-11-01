#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n, m;
int a[MAXN];
int fa[MAXN], lson[MAXN], rson[MAXN];
i64 seg[MAXN << 2];

void update(int o, int l, int r, int p, i64 v) {
    if (l == r) {
        seg[o] = v;
        return;
    }
    int mid = (l + r) >> 1;
    if (p <= mid) update(o << 1, l, mid, p, v);
    else update(o << 1 | 1, mid + 1, r, p, v);
    seg[o] = seg[o << 1] + seg[o << 1 | 1];
}

i64 query(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return seg[o];
    int mid = (l + r) >> 1;
    i64 res = 0;
    if (ql <= mid) res += query(o << 1, l, mid, ql, qr);
    if (qr > mid) res += query(o << 1 | 1, mid + 1, r, ql, qr);
    return res;
}

void build() {
    int hd = 1, tl = n;
    while (tl - hd + 1 >= 2) {
        fa[hd] = fa[hd + 1] = ++tl;
        lson[tl] = hd;
        rson[tl] = hd + 1;
        a[tl] = min(a[hd], a[hd + 1]);
        update(1, 1, n - 1, tl - n, max(a[hd], a[hd + 1]));
        hd += 2;
    }
}


void updateUp(int x) {
    for (x = fa[x]; x; x = fa[x]) {
        a[x] = min(a[lson[x]], a[rson[x]]);
        update(1, 1, n - 1, x - n, max(a[lson[x]], a[rson[x]]));
    }
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    build();
    while (m--) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'C') {
            swap(a[x], a[y]);
            updateUp(x);
            updateUp(y);
        } else {
            cout << query(1, 1, n - 1, x, y) << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
