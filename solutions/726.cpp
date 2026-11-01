#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;

int head[MAXN], to[MAXN], nxt[MAXN], tot;
bool leaf[MAXN];
i64 sum[MAXN], cnt[MAXN], dp[MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        dfs(v);
        cnt[u] += cnt[v];
        dp[u] = max(dp[u], dp[v]);
        sum[u] += sum[v];
    }
    if (cnt[u] > 0) {
        dp[u] = max(dp[u], (sum[u] + cnt[u] - 1) / cnt[u]);
    }
}

void solve() {
    int n;
    cin >> n;

    tot = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        leaf[i] = true;
        cnt[i] = 0;
        dp[i] = 0;
        sum[i] = 0;
    }

    for (int i = 2; i <= n; ++i) {
        int x;
        cin >> x;
        addEdge(x, i);
        leaf[x] = false;
    }

    for (int i = 1; i <= n; ++i) {
        cin >> sum[i];
        if (leaf[i]) cnt[i] = 1;
    }

    dfs(1);
    cout << dp[1] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
