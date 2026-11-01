#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MOD = 1e9 + 7;
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
int dep[MAXN], len;
vector<int> ans; 
i64 pow2[MAXN];
void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    int cnt = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        cnt++;
        dfs(v, u);
    }
    if (cnt == 0) ans.push_back(dep[u]);
    else if (cnt > 1) len = dep[u];
}
void prepare() {
    pow2[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        pow2[i] = pow2[i - 1] * 2 % MOD;
    }
}
void solve() {
    int n;
    cin >> n;
    tot = 0;
    len = 0;
    for (int i = 1; i <= n; i++) head[i] = 0;
    ans.clear();
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    dfs(1, 0);
    if (ans.size() > 2) {
        cout << 0 << endl;
        return;
    

    if (ans.size() == 1) {
        int x = ans[0];
        cout << pow2[x] <<endl;
        return;
    }
    int mn = 0, mx = 0;
    for (int x : ans) {
        mn = min(mn, x);
        mx = max(mx, x);
    }

    if (mn == mx) {
        cout << pow2[len + 1] <<endl;
    } else {
        int tmp = mn - len;
        int tl = mx - tmp - 1;
        i64 res = pow2[tl] * 3 % MOD;
        cout << res << endl;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    prepare();
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
