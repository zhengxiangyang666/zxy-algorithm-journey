#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 3005;
const int MAXM = MAXN * MAXN;

int n;
i64 a[MAXN], b[MAXN], c[MAXN];
i64 f[MAXN], g[MAXN];

int head1[MAXN], to1[MAXM], nxt1[MAXM], tot1;
int head2[MAXN], to2[MAXM], nxt2[MAXM], tot2;

void addEdge(int u, int v) {
    to1[++tot1] = v;
    nxt1[tot1] = head1[u];
    head1[u] = tot1;
    to2[++tot2] = u;
    nxt2[tot2] = head2[v];
    head2[v] = tot2;
}

i64 dfs1(int u) {
    if (f[u] != -1) return f[u];
    f[u] = 1;
    for (int e = head1[u]; e; e = nxt1[e]) {
        int v = to1[e];
        f[u] = max(f[u], dfs1(v) + 1);
    }
    return f[u];
}

i64 dfs2(int u) {
    if (g[u] != -1) return g[u];
    g[u] = 1;
    for (int e = head2[u]; e; e = nxt2[e]) {
        int v = to2[e];
        g[u] = max(g[u], dfs2(v) + 1);
    }
    return g[u];
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        head1[i] = head2[i] = 0;
    }
    tot1 = tot2 = 0;
    fill(f, f + n + 1, -1);
    fill(g, g + n + 1, -1);

    for (int i = 1; i <= n; ++i) {
        cin >> a[i] >> b[i] >> c[i];
        for (int j = 1; j < i; ++j) {
            i64 delta = (b[i] - b[j]) * (b[i] - b[j]) - 4 * (a[i] - a[j]) * (c[i] - c[j]);
            if (a[i] == a[j]) {
                if (b[i] == b[j] && c[i] != c[j]) {
                    int mn = (c[i] > c[j]) ? j : i;
                    int mx = (c[i] > c[j]) ? i : j;
                    addEdge(mn, mx);
                }
            } else {
                if (delta < 0) {
                    int mn = (c[i] > c[j]) ? j : i;
                    int mx = (c[i] > c[j]) ? i : j;
                    addEdge(mn, mx);
                }
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (f[i] == -1) dfs1(i);
        if (g[i] == -1) dfs2(i);
    }

    for (int i = 1; i <= n; ++i) {
        cout << f[i] + g[i] - 1 << ' ';
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
