#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 200005;
const int M = N << 1;

int head[N], to[M], nxt[M], tot;
i64 a[N], sz[N];
i64 ans;

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

i64 C3(i64 x) {
    return x * (x - 1) * (x - 2) / 6;
}

bool is_square(i64 x) {
    i64 r = sqrtl(x);
    return r * r == x;
}

void dfs(int u, int p) {
    sz[u] = 1;
    i64 sum_sub = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == p) continue;
        dfs(v, u);
        sz[u] += sz[v];
        sum_sub += C3(sz[v]);
    }
    if (is_square(a[u])) {
        ans += C3(sz[u]) - sum_sub;
    }
}

void solve() {
    int n;
    cin >> n;

    tot = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = 0;
    }

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }

    ans = 0;
    dfs(1, 0);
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
