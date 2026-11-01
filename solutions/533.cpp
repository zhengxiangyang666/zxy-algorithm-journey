#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int N = 200005;
int head[N], to[N << 1], nxt[N << 1], tot;
i64 a[N];
int n, k, cnt;
i64 xorsum;
void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
i64 dfs(int u, int f) {
    i64 xor1 = a[u];
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        xor1 ^= dfs(v, u);
    }
    if (u != 1 && xor1 == xorsum) {
        cnt++;
        return 0;
    }
    return xor1;
}
void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    tot = 0;
    xorsum = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        xorsum ^= a[i];
    }
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    if (xorsum == 0) {
        cout << "YES\n";
        return;
    }
    cnt = 0;
    dfs(1, 0);
    if (cnt >= 2 && k >= 3)
        cout << "YES\n";
    else
        cout << "NO\n";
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
