#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;
const i64 MASK = ~0LL;

int n, q;
i64 a[MAXN];
i64 segAnd[MAXN << 2];
i64 segAux[MAXN << 2];
i64 tag[MAXN << 2];

void up(int i) {
    int l = i << 1, r = i << 1 | 1;
    segAnd[i] = segAnd[l] & segAnd[r];
    segAux[i] = (segAnd[l] & segAux[r]) | (segAnd[r] & segAux[l]);
}

void lazy(int i, i64 v, int len) {
    segAnd[i] &= v;
    if (len == 1) segAux[i] = (~segAnd[i]) & MASK;
    else segAux[i] &= v;
    tag[i] &= v;
}

void down(int i, int ln, int rn) {
    if (tag[i] != MASK) {
        lazy(i << 1, tag[i], ln);
        lazy(i << 1 | 1, tag[i], rn);
        tag[i] = MASK;
    }
}

void build(int l, int r, int i) {
    tag[i] = MASK;
    if (l == r) {
        segAnd[i] = a[l];
        segAux[i] = (~a[l]) & MASK;
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void rangeAnd(int ql, int qr, i64 x, int l, int r, int i) {
    if (ql <= l && r <= qr) {
        lazy(i, x, r - l + 1);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    if (ql <= mid) rangeAnd(ql, qr, x, l, mid, i << 1);
    if (qr > mid) rangeAnd(ql, qr, x, mid + 1, r, i << 1 | 1);
    up(i);
}

void pointUpdate(int pos, i64 x, int l, int r, int i) {
    if (l == r) {
        segAnd[i] = x;
        segAux[i] = (~x) & MASK;
        return;
    }
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    if (pos <= mid) pointUpdate(pos, x, l, mid, i << 1);
    else pointUpdate(pos, x, mid + 1, r, i << 1 | 1);
    up(i);
}

pair<i64, i64> query(int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) {
        return { segAnd[i], segAux[i] };
    }
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    bool hasL = false, hasR = false;
    pair<i64, i64> left, right;
    if (ql <= mid) {
        hasL = true;
        left = query(ql, qr, l, mid, i << 1);
    }
    if (qr > mid) {
        hasR = true;
        right = query(ql, qr, mid + 1, r, i << 1 | 1);
    }
    if (hasL && hasR) {
        i64 g = left.first & right.first;
        i64 f = (left.first & right.second) | (right.first & left.second);
        return { g, f };
    }
    else if (hasL) {
        return left;
    }
    else {
        return right;
    }
}

int findZeroBit(int l, int r, int i, int ql, int qr, int k) {
    if (segAnd[i] & (1LL << k)) return -1;
    if (l == r) return (l >= ql && l <= qr) ? l : -1;
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    if (ql <= mid) {
        int res = findZeroBit(l, mid, i << 1, ql, qr, k);
        if (res != -1) return res;
    }
    if (qr > mid) {
        return findZeroBit(mid + 1, r, i << 1 | 1, ql, qr, k);
    }
    return -1;
}

void solve() {
    cin >> n >> q;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    build(1, n, 1);

    while (q--) {
        int op;
        cin >> op;
        if (op == 1) {
            int l, r;
            i64 x;
            cin >> l >> r >> x;
            rangeAnd(l, r, x, 1, n, 1);
        }
        else if (op == 2) {
            int s;
            i64 x;
            cin >> s >> x;
            pointUpdate(s, x, 1, n, 1);
        }
        else {
            int l, r;
            cin >> l >> r;
            auto res = query(l, r, 1, n, 1);
            i64 g = res.first;
            i64 f = res.second;
            if (f == 0) {
                cout << g << '\n';
                continue;
            }
            for (int k = 63; k >= 0; --k) {
                if (f & (1LL << k)) {
                    int p = findZeroBit(1, n, 1, l, r, k);
                    if (p == -1) continue;
                    i64 ans = MASK;
                    if (l <= p - 1) {
                        ans &= query(l, p - 1, 1, n, 1).first;
                    }
                    if (p + 1 <= r) {
                        ans &= query(p + 1, r, 1, n, 1).first;
                    }
                    cout << ans << '\n';
                    break;
                }
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
