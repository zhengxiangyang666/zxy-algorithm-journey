#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
int deg[MAXN];

struct State {
    bool d[3];
};

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
    deg[u]++;
}

State dfs(int u, int f) {
    State cur;
    cur.d[0] = true; cur.d[1] = false; cur.d[2] = false;

    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        State son = dfs(v, u);
        State nxt;
        nxt.d[0] = nxt.d[1] = nxt.d[2] = false;
        for (int r = 0; r < 3; ++r) {
            if (!cur.d[r]) continue;
            for (int s = 0; s < 3; ++s) {
                if (!son.d[s]) continue;
                nxt.d[(r + s) % 3] = true;
            }
        }
        cur = nxt;
    }

    State res;
    res.d[0] = res.d[1] = res.d[2] = false;

    if (deg[u] == 1 && u != 1) {
        res.d[1] = true;
        return res;
    }

    res = cur;
    res.d[1] = true;
    return res;
}

void solve() {
    int n;
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        deg[i] = 0;
    }
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }

    if (n == 1) {
        cout << "NO" << endl;
        return;
    }

    State ans = dfs(1, 0);
    cout << (ans.d[0] ? "YES" : "NO") << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
