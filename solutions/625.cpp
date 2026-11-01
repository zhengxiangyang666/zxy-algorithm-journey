#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200001;

int n, k;
int arr[MAXN];

int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int fa[MAXN], son[MAXN], top[MAXN];
i64 money[MAXN];

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs1(int u, int f) {
    fa[u] = f;
    son[u] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs1(v, u);
        if (son[u] == 0 || money[son[u]] < money[v]) {
            son[u] = v;
        }
    }
    money[u] = money[son[u]] + arr[u];
}

void dfs2(int u, int t) {
    top[u] = t;
    if (son[u] == 0) return;
    dfs2(son[u], t);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa[u] && v != son[u]) {
            dfs2(v, v);
        }
    }
}

i64 compute() {
    vector<i64> vals;
    for (int i = 1; i <= n; ++i) {
        if (top[i] == i) vals.push_back(money[i]);
    }
    sort(vals.begin(), vals.end(), greater<i64>());
    i64 ans = 0;
    for (int i = 0; i < k && i < (int)vals.size(); ++i) {
        ans += vals[i];
    }
    return ans;
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) cin >> arr[i];
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    dfs1(1, 0);
    dfs2(1, 1);
    cout << compute() << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
