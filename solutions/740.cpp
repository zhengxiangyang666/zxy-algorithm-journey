#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXM = 400005;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int indeg[MAXN], dp[MAXN];
int n;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void solve() {
    cin >> n;

    tot = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = -1;
        indeg[i] = 0;
        dp[i] = 1;
    }

    for (int i = 1; i <= n; ++i) {
        int k;
        cin >> k;
        while (k--) {
            int pre;
            cin >> pre;
            addEdge(pre, i);
            ++indeg[i];
        }
    }

    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }

    int cnt = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        ++cnt;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            dp[v] = max(dp[v], dp[u] + (u > v ? 1 : 0));
            if (--indeg[v] == 0) q.push(v);
        }
    }

    if (cnt != n) {
        cout << -1 << endl;
        return;
    }

    int ans = 0;
    for (int i = 1; i <= n; ++i) ans = max(ans, dp[i]);
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
