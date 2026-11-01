#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n;
i64 ans;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg, w[MAXN << 1];
int val[MAXN], fa[MAXN], faW[MAXN];
map<int, i64> sum[MAXN];

void addEdge(int u, int v, int c) {
    to[++cntg] = v;
    w[cntg] = c;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs1(int u, int f) {
    fa[u] = f;
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        faW[v] = w[i];
        dfs1(v, u);
        sum[u][val[v]] += w[i];
        ans += w[i];
    }
    ans -= sum[u][val[u]];
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        sum[i].clear();
    }
    cntg = 0;
    ans = 0;

    for (int i = 1; i <= n; ++i) cin >> val[i];

    for (int i = 1; i < n; ++i) {
        int u, v, c;
        cin >> u >> v >> c;
        addEdge(u, v, c);
        addEdge(v, u, c);
    }

    dfs1(1, 0);

    int q;
    cin >> q;
    while (q--) {
        int v, x;
        cin >> v >> x;

        if (val[v] == x) {
            cout << ans << endl;
            continue;
        }

        int old = val[v];

        ans += sum[v][old] - sum[v][x];

        if (fa[v] != 0) {
            int p = fa[v];
            int edgeW = faW[v];
            i64 oldCost = (old == val[p]) ? 0 : edgeW;
            i64 newCost = (x == val[p]) ? 0 : edgeW;
            ans += newCost - oldCost;

            sum[p][old] -= edgeW;
            sum[p][x] += edgeW;
        }

        val[v] = x;
        cout << ans << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
