#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXT = MAXN * 40;

int n;
int arr[MAXN], sorted[MAXN], cntv;

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int root[MAXN];
int ls[MAXT], rs[MAXT], siz[MAXT], cntt;
int ans[MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void pushUp(int i) {
    siz[i] = siz[ls[i]] + siz[rs[i]];
}

int getRank(int x) {
    return int(lower_bound(sorted + 1, sorted + cntv + 1, x) - sorted);
}

int add(int pos, int l, int r, int i) {
    int rt = i;
    if (rt == 0) rt = ++cntt;
    if (l == r) {
        siz[rt]++;
    } else {
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            ls[rt] = add(pos, l, mid, ls[rt]);
        } else {
            rs[rt] = add(pos, mid + 1, r, rs[rt]);
        }
        pushUp(rt);
    }
    return rt;
}

int mergeTree(int l, int r, int a, int b) {
    if (a == 0 || b == 0) return a + b;
    if (l == r) {
        siz[a] += siz[b];
    } else {
        int mid = (l + r) >> 1;
        ls[a] = mergeTree(l, mid, ls[a], ls[b]);
        rs[a] = mergeTree(mid + 1, r, rs[a], rs[b]);
        pushUp(a);
    }
    return a;
}

int query(int ql, int qr, int l, int r, int i) {
    if (ql > qr || i == 0) return 0;
    if (ql <= l && r <= qr) return siz[i];
    int mid = (l + r) >> 1;
    int res = 0;
    if (ql <= mid) res += query(ql, qr, l, mid, ls[i]);
    if (qr > mid) res += query(ql, qr, mid + 1, r, rs[i]);
    return res;
}

void dfs(int u, int fa) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs(v, u);
        root[u] = mergeTree(1, cntv, root[u], root[v]);
    }
    ans[u] = query(arr[u] + 1, cntv, 1, cntv, root[u]);
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
        sorted[i] = arr[i];
    }

    for (int i = 1; i < n; ++i) {
        int fa;
        cin >> fa;
        addEdge(fa, i + 1);
        addEdge(i + 1, fa);
    }

    sort(sorted + 1, sorted + n + 1);
    cntv = unique(sorted + 1, sorted + n + 1) - (sorted + 1);

    for (int i = 1; i <= n; ++i) {
        arr[i] = getRank(arr[i]);
        root[i] = add(arr[i], 1, cntv, root[i]);
    }

    dfs(1, 0);

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
