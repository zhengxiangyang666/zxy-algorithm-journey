#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100001;
int n, m;
int arr[MAXN];
int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], tot;
int fa[MAXN], siz[MAXN], son[MAXN];
priority_queue<int, vector<int>, greater<int>> q[MAXN];
int rest[MAXN], restCnt = 0;
i64 ans[MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs1(int u, int f) {
    fa[u] = f;
    siz[u] = 1;
    son[u] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs1(v, u);
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
}

void dfs2(int u, int keep) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa[u] && v != son[u]) {
            dfs2(v, 0);
        }
    }
    if (son[u]) {
        dfs2(son[u], 1);
        swap(q[u], q[son[u]]);
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v != fa[u] && v != son[u]) {
                while (q[v].size()) {
                    q[u].push(q[v].top());
                    q[v].pop();
                }
            }
        }
    }

    if (q[u].empty()) {
        q[u].push(arr[u]);
    } else {
        int x = q[u].top();
        q[u].pop();
        q[u].push(max(arr[u], x));
        rest[++restCnt] = min(arr[u], x);
    }
}

void solve() {
    cin >> n;
    m = n - 1;
    for (int i = 1; i <= n; i++) cin >> arr[i];
    for (int i = 2; i <= n; i++) {
        int p; cin >> p;
        addEdge(p, i);
        addEdge(i, p);
    }

    dfs1(1, 0);
    dfs2(1, 1);

    int cnt = q[1].size();
    i64 sum = 0;
    while (q[1].size()) {
        sum += q[1].top();
        q[1].pop();
    }

    for (int i = 1; i <= n; i++) ans[i] = -1;
    ans[cnt] = sum;
    sort(rest + 1, rest + restCnt + 1, greater<int>());
    for (int i = cnt + 1; i <= n; i++) {
        ans[i] = ans[i - 1] + rest[i - cnt];
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << ' ';
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
