#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 400005;
const int MAXM = 800005;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
int deg[MAXN], dp[MAXN];
void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void solve() {
    int n, k;
    cin >> n >> k;
    tot = 0;
    for (int i = 1; i <= n; i++) head[i] = deg[i] = dp[i] = 0;
    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
        deg[u]++;
        deg[v]++;
    }
    queue<int> q;
    for (int i = 1; i <= n; i++) if (deg[i] <= 1) { dp[i] = 1; q.push(i); }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (dp[v] == 0) {
                deg[v]--;
                if (deg[v] == 1) { dp[v] = dp[u] + 1; q.push(v); }
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) if (dp[i] > k) ans++;
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
