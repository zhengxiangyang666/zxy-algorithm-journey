#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 1e5 + 5;
const int V = 1e5;
const int MAXT = 306 * MAXN;
int n, q;
int root[MAXN], cnt[MAXT];
int l[MAXT], r[MAXT];
int tot;

int update(int pos, int L, int R, int rt) {
    int cur = ++tot;
    l[cur] = l[rt];
    r[cur] = r[rt];
    cnt[cur] = cnt[rt] + 1;
    if (L == R) return cur;
    int mid = (L + R) >> 1;
    if (pos <= mid) l[cur] = update(pos, L, mid, l[rt]);
    else r[cur] = update(pos, mid + 1, R, r[rt]);
    return cur;
}

int query(int k, int L, int R, int rt1, int rt2) {
    if (L == R) return L;
    int mid = (L + R) >> 1;
    int cntLeft = cnt[l[rt2]] - cnt[l[rt1]];
    if (cntLeft >= k) return query(k, L, mid, l[rt1], l[rt2]);
    return query(k - cntLeft, mid + 1, R, r[rt1], r[rt2]);
}

void solve() {
    cin >> n >> q;
    int rt = 0;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        while (x) {
            rt = update(x, 1, V, rt);
            x >>= 1;
        }
        root[i] = rt;
    }
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        int rtl = root[l - 1], rtr = root[r];
        int all = cnt[rtr] - cnt[rtl];
        if (all <= k) { cout << 0 << "\n"; continue; }
        cout << query(all - k, 1, V, rtl, rtr) << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
