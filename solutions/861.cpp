#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n, m, tot;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1];
int dep[MAXN], siz[MAXN], son[MAXN], fa[MAXN];
int cntDep[MAXN];
i64 ans;
vector<set<int>> e;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs1(int u, int f) {
    fa[u] = f;
    siz[u] = 1;
    son[u] = 0;
    dep[u] = dep[f] + 1;
    i64 sum = 0;
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        dfs1(v, u);
        siz[u] += siz[v];
        sum += 1LL * siz[v] * (siz[v] - 1) / 2;
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
    ans -= 1LL * dep[u] * ((1LL * siz[u] * (siz[u] - 1) / 2) - sum);
}

void effect(int u) {
    cntDep[dep[u]]++;
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        effect(v);
    }
}

void cancel(int u) {
    cntDep[dep[u]]--;
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        cancel(v);
    }
}

void query(int u, int lca) {
    ans += 1LL * cntDep[dep[u]] * (dep[u] - dep[lca]);
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        query(v, lca);
    }
}

void dfs2(int u, int keep) {
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v != son[u]) {
            dfs2(v, 0);
        }
    }
    if (son[u]) {
        dfs2(son[u], 1);
    }
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v != son[u]) {
            query(v, u);
            effect(v);
        }
    }
    cntDep[dep[u]]++;
    if (!keep) {
        cancel(u);
    }
}

bool cmp(int a, int b) {
    return dep[a] < dep[b];
}

void solve() {
    cin >> n >> m;
    e.assign(n + 1, {});
    for (int i = 1; i < n; ++i) {
        e[i].insert(i + 1);
    }
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        e[u].insert(v);
    }

    tot = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
    }
    for (int i = 1; i < n; ++i) {
        int parent = *e[i].rbegin();
        addEdge(parent, i);
    }

    ans = 0;
    dep[0] = 0;
    dfs1(n, 0);

    vector<int> b(n + 1);
    for (int i = 1; i <= n; ++i) b[i] = i;
    sort(b.begin() + 1, b.end(), cmp);
    for (int i = 1; i <= n; ++i) {
        ans += 1LL * dep[b[i]] * (n - i);
    }

    fill(cntDep, cntDep + n + 2, 0);
    dfs2(n, 1);

    cout << ans << endl;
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
