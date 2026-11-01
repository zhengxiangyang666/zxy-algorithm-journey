#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int maxn = 200005;
int head[maxn], to[maxn * 2], nxt[maxn * 2], tot;
int depth[maxn];
i64 ans;
void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
int dfs(int u, int fa) {
    depth[u] = depth[fa] + 1;
    int mx1 = depth[u], mx2 = depth[u];
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == fa) continue;
        int cur = dfs(v, u);
        if (cur > mx1) {
            mx2 = mx1;
            mx1 = cur;
        } else if (cur > mx2) {
            mx2 = cur;
        }
    }
    ans += mx2 - depth[u];
    return mx1;
}
void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) head[i] = 0;
    tot = 0;
    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        add(i, p);
        add(p, i);
    }
    depth[0] = -1;
    ans = 0;
    dfs(1, 0);
    cout << ans + n << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
