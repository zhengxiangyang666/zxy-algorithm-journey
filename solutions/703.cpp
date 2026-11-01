#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2010;

int n, m, id, fg, cntd;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], deg[MAXN];
int dfn[MAXN], from[MAXN];
int col[MAXN];

void addEdge(int u, int v) {
    to[++id] = v;
    nxt[id] = head[u];
    head[u] = id;
}

void clear_all() {
    for (int i = 0; i <= n; ++i) {
        head[i] = deg[i] = dfn[i] = from[i] = col[i] = 0;
    }
    id = fg = cntd = 0;
}

void dfs(int u, int fa) {
    dfn[u] = ++cntd;
    from[u] = fa;
    for (int e = head[u]; e && !fg; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        if (!dfn[v]) {
            dfs(v, u);
        } else if (dfn[u] < dfn[v]) {
            vector<int> cyc;
            for (int i = v; i != u; i = from[i]) cyc.push_back(i);
            cyc.push_back(u);

            for (int i = 0; i <= n; ++i) col[i] = 0;
            for (int node : cyc) col[node] = 1;

            for (int node : cyc) {
                if (deg[node] < 4) continue;
                int cnt = 0;
                for (int e2 = head[node]; e2 && cnt < 2; e2 = nxt[e2]) {
                    if (!col[to[e2]]) cnt++;
                }
                if (cnt >= 2) {
                    cout << "YES\n";
                    cout << (int)cyc.size() + 2 << '\n';
                    for (int i = 0; i < (int)cyc.size(); ++i) {
                        cout << cyc[i] << ' ' << cyc[(i + 1) % (int)cyc.size()] << '\n';
                    }
                    cnt = 0;
                    for (int e2 = head[node]; e2 && cnt < 2; e2 = nxt[e2]) {
                        if (!col[to[e2]]) {
                            cout << node << ' ' << to[e2] << '\n';
                            cnt++;
                        }
                    }
                    fg = 1;
                    return;
                }
            }
        }
    }
}

void solve() {
    cin >> n >> m;
    clear_all();

    for (int i = 0; i < m; ++i) {
        int x, y;
        cin >> x >> y;
        addEdge(x, y);
        addEdge(y, x);
        deg[x]++;
        deg[y]++;
    }

    for (int i = 1; i <= n && !fg; ++i) {
        if (deg[i] < 4) continue;
        for (int j = 0; j <= n; ++j) dfn[j] = from[j] = 0;
        cntd = 0;
        dfs(i, 0);
    }
    if (!fg) cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
