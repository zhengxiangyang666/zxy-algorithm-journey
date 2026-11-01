#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXM = MAXN << 1;
const int INF = 1e9;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int dp[MAXN][2];
string s;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int fa) {
    dp[u][0] = dp[u][1] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs(v, u);
        dp[u][0] += min(dp[v][0], dp[v][1] + 1);
        dp[u][1] += min(dp[v][1], dp[v][0] + 1);
    }
    if (s[u] == 'P') dp[u][1] = INF;
    else if (s[u] == 'S') dp[u][0] = INF;
}

void solve() {
    int n;
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    for (int i = 2; i <= n; ++i) {
        int a;
        cin >> a;
        addEdge(i, a);
        addEdge(a, i);
    }
    cin >> s;
    s = " " + s;

    dfs(1, 0);
    cout << min(dp[1][0], dp[1][1]) << '\n';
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
