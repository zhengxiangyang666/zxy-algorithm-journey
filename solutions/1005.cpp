#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int n, a[N], b[N];
int ca[N], cb[N];
int tot;
int *p, *belong;
vector<int> g[N];
int mt[N], vis[N];

bool dfs(int u) {
    for (int v : g[u]) {
        if (vis[v]) continue;
        vis[v] = 1;
        if (!mt[v] || dfs(mt[v])) {
            mt[v] = u;
            return true;
        }
    }
    return false;
}

void mark(int x) {
    belong[x] = tot;
    int y = p[x];
    if (!belong[y]) mark(y);
}

int getCycle() {
    tot = 0;
    for (int i = 1; i <= n; ++i) {
        if (belong[i]) continue;
        ++tot;
        mark(i);
    }
    return tot;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];
    p = a; belong = ca;
    int A = getCycle();
    p = b; belong = cb;
    int B = getCycle();
    for (int i = 1; i <= n; ++i) g[ca[i]].push_back(cb[i]);
    int ans = n;
    for (int u = 1; u <= A; ++u) {
        for (int v = 1; v <= B; ++v) vis[v] = 0;
        if (dfs(u)) --ans;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
