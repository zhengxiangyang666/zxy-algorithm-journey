#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MOD = 1e9 + 7;

int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
int deg[MAXN];
i64 fac[MAXN];

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
    deg[u]++;
}

void init() {
    fac[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fac[i] = fac[i - 1] * i % MOD;
    }
}

void solve() {
    int n, m;
    cin >> n >> m;

    tot = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = 0;
        deg[i] = 0;
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }

    if (m != n - 1) {
        cout << 0 << endl;
        return;
    }

    i64 ans = 1;
    int nonLeaf = 0;

    for (int u = 1; u <= n; u++) {
        if (deg[u] > 1) nonLeaf++;

        int leafCnt = 0, nonLeafCnt = 0;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (deg[v] == 1) leafCnt++;
            else nonLeafCnt++;
        }

        if (nonLeafCnt > 2) {
            cout << 0 << endl;
            return;
        }

        ans = ans * fac[leafCnt] % MOD;
    }

    if (nonLeaf > 1) ans = ans * 2 * 2 % MOD;
    cout << ans * 2 % MOD << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();

    int T;
    cin >> T;
    while (T--) solve();

    return 0;
}
