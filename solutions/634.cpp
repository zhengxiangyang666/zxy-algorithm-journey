#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
在线

const int MAXN = 200005;
const int MAXT = MAXN * 22;

int n, m;
int arr[MAXN];
int root[MAXN];
int lc[MAXT], rc[MAXT];
int lateLeft[MAXT];
int tot;

int build(int l, int r) {
    int rt = ++tot;
    lateLeft[rt] = 0;
    if (l < r) {
        int mid = (l + r) >> 1;
        lc[rt] = build(l, mid);
        rc[rt] = build(mid + 1, r);
    }
    return rt;
}

int update(int pos, int val, int l, int r, int rt) {
    int cur = ++tot;
    lc[cur] = lc[rt];
    rc[cur] = rc[rt];
    lateLeft[cur] = lateLeft[rt];
    if (l == r) {
        lateLeft[cur] = val;
    }
    else {
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            lc[cur] = update(pos, val, l, mid, lc[rt]);
        }
        else {
            rc[cur] = update(pos, val, mid + 1, r, rc[rt]);
        }
        lateLeft[cur] = min(lateLeft[lc[cur]], lateLeft[rc[cur]]);
    }
    return cur;
}

int query(int pos, int l, int r, int rt) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (lateLeft[lc[rt]] < pos) {
        return query(pos, l, mid, lc[rt]);
    }
    else {
        return query(pos, mid + 1, r, rc[rt]);
    }
}

void prepare() {
    tot = 0;
    root[0] = build(0, n);
    for (int i = 1; i <= n; ++i) {
        if (arr[i] > n || arr[i] < 0) {
            root[i] = root[i - 1];
        }
        else {
            root[i] = update(arr[i], i, 0, n, root[i - 1]);
        }
    }
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> arr[i];
    prepare();
    while (m--) {
        int l, r;
        cin >> l >> r;
        cout << query(l, 0, n, root[r]) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

离线#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

struct Query {
    int l, r, id;
};

int n, m;
int a[MAXN];
int ans[MAXN];
int mn[MAXN << 2];

bool cmp(const Query& x, const Query& y) {
    return x.r < y.r;
}

void update(int val, int pos, int l, int r, int rt) {
    if (l == r) {
        mn[rt] = pos;
        return;
    }
    int mid = (l + r) >> 1;
    if (val <= mid) update(val, pos, l, mid, rt << 1);
    else update(val, pos, mid + 1, r, rt << 1 | 1);
    mn[rt] = min(mn[rt << 1], mn[rt << 1 | 1]);
}

int query(int limit, int l, int r, int rt) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (mn[rt << 1] < limit) return query(limit, l, mid, rt << 1);
    return query(limit, mid + 1, r, rt << 1 | 1);
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<Query> qs(m);
    for (int i = 0; i < m; ++i) {
        cin >> qs[i].l >> qs[i].r;
        qs[i].id = i;
    }

    sort(qs.begin(), qs.end(), cmp);

    int sz = n + 2;
    int cur = 0;
    for (auto &q : qs) {
        while (cur < q.r) {
            ++cur;
            if (a[cur] <= n) {
                update(a[cur], cur, 0, sz, 1);
            }
        }
        ans[q.id] = query(q.l, 0, sz, 1);
    }

    for (int i = 0; i < m; ++i) {
        cout << ans[i] << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
