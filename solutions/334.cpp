#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;
i64 seg[MAXN];   // 线段树数组，存储异或值

void pushup(int u) {
    seg[u] = seg[u << 1] ^ seg[u << 1 | 1];
}

void build(int u, int l, int r) {
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(u << 1, l, mid);
    build(u << 1 | 1, mid + 1, r);
    pushup(u);
}

int query(int u, int l, int r, int x, i64 v) {
    if (l == r) return 0;
    int mid = (l + r) >> 1;
    int ls = u << 1;
    int rs = u << 1 | 1;
    if (x <= mid) {
        return query(ls, l, mid, x, v) 
             + (( (seg[ls] ^ v) < seg[rs] ) ? (r - mid) : 0);
    } else {
        return query(rs, mid + 1, r, x, v) 
             + (( seg[ls] >= (seg[rs] ^ v) ) ? (mid - l + 1) : 0);
    }
}

void solve() {
    int n, q;
    cin >> n >> q;
    int leaf_start = 1 << n;
    int leaf_end = 1 << (n + 1);
    for (int i = leaf_start; i < leaf_end; ++i) {
        cin >> seg[i];
    }
    build(1, 1, leaf_start);

    while (q--) {
        int x, new_val;
        cin >> x >> new_val;
        int old_val = seg[leaf_start + x - 1];
        int diff = old_val ^ new_val;
        cout << query(1, 1, leaf_start, x, diff) << endl;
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
