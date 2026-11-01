#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int head[N], to[N << 1], nxt[N << 1], tot;
int dist[N], before[N], cha[N];
int r1, r2;
bool tag[N], sp[N];
set<int> l, r;

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == before[u] || v == r1 || v == r2) continue;
        before[v] = u;
        dist[v] = dist[u] + 1;
        dfs(v);
    }
}

void dfs2(int u) {
    tag[u] = sp[u];
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == before[u] || v == r1 || v == r2) continue;
        dfs2(v);
        tag[u] |= tag[v];
    }
}

void dfs3(int u) {
    int cnt = 0, curcha = cha[before[u]];
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == before[u] || v == r1 || v == r2) continue;
        if (tag[v]) cnt++;
        if (cnt >= 2) curcha = dist[u];
    }
    if (sp[u]) {
        int val = (curcha == -1 ? dist[u] : curcha);
        if (before[r1] == r2) {
            if (u == r1 || before[u] != -1) l.insert(val);
        } else {
            if (u == r2 || before[u] != -1) r.insert(val);
        }
    }
    cha[u] = curcha;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == before[u] || v == r1 || v == r2) continue;
        dfs3(v);
    }
}

int diameter(int n) {
    for (int i = 1; i <= n; ++i) before[i] = 0;
    for (int i = 1; i <= n; ++i) dist[i] = 0;
    before[1] = -1;
    dist[1] = 0;
    dfs(1);
    int u = 1;
    for (int i = 2; i <= n; ++i)
        if (dist[i] > dist[u]) u = i;

    for (int i = 1; i <= n; ++i) before[i] = 0;
    for (int i = 1; i <= n; ++i) dist[i] = 0;
    before[u] = -1;
    dist[u] = 0;
    dfs(u);
    int end = u;
    for (int i = 1; i <= n; ++i)
        if (dist[i] > dist[end]) end = i;
    int len = dist[end];

    int mid = len / 2;
    int p = end;
    for (int i = 0; i < mid; ++i) p = before[p];
    r2 = p;
    r1 = before[p];
    return len;
}

void solve() {
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    for (int i = 2; i <= n; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }

    int len = diameter(n);
    int k = len / 2;

    for (int i = 1; i <= n; ++i) before[i] = 0;
    for (int i = 1; i <= n; ++i) dist[i] = 0;
    before[r1] = -1;
    dist[r1] = 0;
    dfs(r1);

    for (int i = 1; i <= n; ++i) before[i] = 0;
    for (int i = 1; i <= n; ++i) dist[i] = 0;
    before[r2] = -1;
    dist[r2] = 0;
    dfs(r2);

    for (int i = 1; i <= n; ++i) sp[i] = (dist[i] == k);

    for (int i = 1; i <= n; ++i) tag[i] = 0;
    for (int i = 1; i <= n; ++i) cha[i] = -1;
    l.clear(); r.clear();

    for (int i = 1; i <= n; ++i) before[i] = 0;
    for (int i = 1; i <= n; ++i) dist[i] = 0;
    before[r1] = -1;
    dist[r1] = 0;
    dfs2(r1);
    cha[r1] = -1;
    dfs3(r1);

    for (int i = 1; i <= n; ++i) before[i] = 0;
    for (int i = 1; i <= n; ++i) dist[i] = 0;
    before[r2] = -1;
    dist[r2] = 0;
    dfs2(r2);
    cha[r2] = -1;
    dfs3(r2);

    set<int> ans;
    ans.insert(len);
    for (int x : l)
        for (int y : r)
            ans.insert(x + y + 1);

    cout << ans.size() << " ";
    for (int x : ans) cout << x << " ";
    cout << "\n";

    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        sp[i] = false;
        tag[i] = false;
        cha[i] = 0;
        before[i] = 0;
        dist[i] = 0;
    }
    tot = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
