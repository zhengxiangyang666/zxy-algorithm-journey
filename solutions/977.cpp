#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MOD = 998244353;

int n;
int c[MAXN], C[MAXN];
vector<int> b[MAXN];

int fa[MAXN], siz[MAXN], son[MAXN];

int colorCnt[MAXN];

i64 fCur, gCur, sum, tem;

i64 f[MAXN], g[MAXN];

i64 pw[MAXN];

void addPoint(int u) {
    int cl = c[u];
    fCur = (fCur + pw[colorCnt[cl] + 1] - pw[colorCnt[cl]] + MOD) % MOD;
    gCur = (gCur + pw[C[cl] - colorCnt[cl] - 1] - pw[C[cl] - colorCnt[cl]] + MOD) % MOD;
    ++colorCnt[cl];
}

void delPoint(int u) {
    int cl = c[u];
    --colorCnt[cl];
    gCur = (gCur + pw[C[cl] - colorCnt[cl]] - pw[C[cl] - colorCnt[cl] - 1] + MOD) % MOD;
    fCur = (fCur + pw[colorCnt[cl]] - pw[colorCnt[cl] + 1] + MOD) % MOD;
}

void dfs1(int u, int f) {
    fa[u] = f;
    siz[u] = 1;
    son[u] = 0;
    for (int v : b[u]) {
        if (v == f) continue;
        dfs1(v, u);
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
}

void effect(int u) {
    addPoint(u);
    for (int v : b[u]) {
        if (v == fa[u]) continue;
        effect(v);
    }
}

void cancel(int u) {
    delPoint(u);
    for (int v : b[u]) {
        if (v == fa[u]) continue;
        cancel(v);
    }
}

void dfs2(int u, int keep) {
    for (int v : b[u]) {
        if (v == fa[u] || v == son[u]) continue;
        dfs2(v, 0);
    }

    if (son[u]) {
        dfs2(son[u], 1);
    }

    addPoint(u);

    for (int v : b[u]) {
        if (v == fa[u] || v == son[u]) continue;
        effect(v);
    }

    f[u] = fCur;
    g[u] = gCur;

    i64 h = g[u] * g[u] % MOD;
    i64 k = g[u];
    for (int v : b[u]) {
        if (v == fa[u]) continue;
        h = (h + f[v] * f[v]) % MOD;
        k = (k + f[v]) % MOD;
    }
    sum = (sum + f[u] * g[u] * 2) % MOD;
    sum = (sum + MOD + h - k * k % MOD) % MOD;

    if (keep == 0) {
        cancel(u);
    }
}

void solve() {
    cin >> n;
    memset(C, 0, sizeof(C));
    for (int i = 1; i <= n; ++i) {
        cin >> c[i];
        C[c[i]]++;
    }
    for (int i = 1; i <= n; ++i) {
        b[i].clear();
    }
    for (int i = 1; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        b[x].push_back(y);
        b[y].push_back(x);
    }
    memset(colorCnt, 0, sizeof(colorCnt));
    fCur = 0;
    sum = 0;
    tem = 0;
    for (int i = 1; i <= n; ++i) {
        tem = (tem + pw[C[i]]) % MOD;
    }
    gCur = tem;

    dfs1(1, 0);
    dfs2(1, 0);
    cout << sum << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int i = 1; i < MAXN; ++i) {
        pw[i] = (pw[i - 1] * 2 + 1) % MOD;
    }
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
