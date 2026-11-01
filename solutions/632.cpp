#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXT = MAXN * 22;

int n, m, s;
int arr[MAXN];
int sorted[MAXN];

int root[MAXN];
int lson[MAXT], rson[MAXT], sz[MAXT];
int tot;

int build(int l, int r) {
    int rt = ++tot;
    sz[rt] = 0;
    if (l < r) {
        int mid = (l + r) >> 1;
        lson[rt] = build(l, mid);
        rson[rt] = build(mid + 1, r);
    }
    return rt;
}

int insert(int pos, int l, int r, int rt) {
    int cur = ++tot;
    lson[cur] = lson[rt];
    rson[cur] = rson[rt];
    sz[cur] = sz[rt] + 1;
    if (l < r) {
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            lson[cur] = insert(pos, l, mid, lson[rt]);
        }
        else {
            rson[cur] = insert(pos, mid + 1, r, rson[rt]);
        }
    }
    return cur;
}

int query(int k, int l, int r, int u, int v) {
    if (l == r) return l;
    int lsize = sz[lson[v]] - sz[lson[u]];
    int mid = (l + r) >> 1;
    if (lsize >= k) {
        return query(k, l, mid, lson[u], lson[v]);
    }
    else {
        return query(k - lsize, mid + 1, r, rson[u], rson[v]);
    }
}

void prepare() {
    tot = 0;
    for (int i = 1; i <= n; ++i) sorted[i] = arr[i];
    sort(sorted + 1, sorted + n + 1);
    s = unique(sorted + 1, sorted + n + 1) - (sorted + 1);
    root[0] = build(1, s);
    for (int i = 1; i <= n; ++i) {
        int x = lower_bound(sorted + 1, sorted + s + 1, arr[i]) - sorted;
        root[i] = insert(x, 1, s, root[i - 1]);
    }
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> arr[i];
    prepare();
    while (m--) {
        int l, r, k;
        cin >> l >> r >> k;
        int rank = query(k, 1, s, root[l - 1], root[r]);
        cout << sorted[rank] << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
