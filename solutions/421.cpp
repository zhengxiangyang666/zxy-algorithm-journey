#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int deg[MAXN];
char col[MAXN];
int cnt[4];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
    deg[u]++;
    deg[v]++;
}

void dfs(int u, int fa) {
    if (deg[u] == 1 && u != 1) {
        if (col[u] == '0') cnt[0]++;
        else if (col[u] == '1') cnt[1]++;
        else cnt[2]++;
    } else if (u != 1 && col[u] == '?') {
        cnt[3]++;
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs(v, u);
    }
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
        int x, y;
        cin >> x >> y;
        addEdge(x, y);
        addEdge(y, x);
    }
    for (int i = 1; i <= n; ++i) cin >> col[i];

    memset(cnt, 0, sizeof(cnt));
    dfs(1, 0);

    int ans;
    if (col[1] == '?') {
        if (cnt[0] == cnt[1]) {
            ans = max(cnt[0], cnt[1]) + (cnt[2] + (cnt[3] & 1)) / 2;
        } else {
            ans = max(cnt[0], cnt[1]) + cnt[2] / 2;
        }
    } else {
        int need = 1 - (col[1] - '0');
        ans = cnt[need] + (cnt[2] + 1) / 2;
    }
    cout << ans << '\n';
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
