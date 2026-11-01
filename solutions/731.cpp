#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXM = 400005;

int head[MAXN], to[MAXM], nxt[MAXM], tot = 1;
int dfn[MAXN], low[MAXN], cntd;
int estk[MAXM], etop;
int belong[MAXM];
int vbccCnt;
int cnt[MAXM];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void tarjan(int u, int pe) {
    dfn[u] = low[u] = ++cntd;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (e == (pe ^ 1)) continue;
        if (!dfn[v]) {
            estk[++etop] = e;
            tarjan(v, e);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                ++vbccCnt;
                while (true) {
                    int id = estk[etop--];
                    belong[id] = vbccCnt;
                    if (id == e) break;
                }
            }
        } else if (dfn[v] < dfn[u]) {
            estk[++etop] = e;
            low[u] = min(low[u], dfn[v]);
        }
    }
}

void solve() {
    int n, m;
    cin >> n >> m;

    tot = 1;
    cntd = 0;
    etop = 0;
    vbccCnt = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        dfn[i] = low[i] = 0;
    }
    for (int i = 0; i <= 2 * m + 5; ++i) {
        belong[i] = 0;
        cnt[i] = 0;
    }

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) tarjan(i, 0);
    }

    vector<int> used;
    for (int u = 1; u <= n; ++u) {
        used.clear();
        for (int e = head[u]; e; e = nxt[e]) {
            int id = belong[e];
            if (cnt[id] == 0) used.push_back(id);
            ++cnt[id];
        }
        int ans = 0;
        for (int id : used) {
            ans += cnt[id] / 2;
            cnt[id] = 0;
        }
        cout << ans << (u == n ? '\n' : ' ');
    }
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
