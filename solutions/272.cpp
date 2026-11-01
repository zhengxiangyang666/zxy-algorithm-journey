#include <iostream>
#include <cstring>
using namespace std;
using ll = long long;

const ll MOD = 1e9 + 7;
const int N = 300005, M = 600005;

int n;
int head[N], to[M], nxt[M], cnt;
ll sz[N], dp[N];

void init() {
    cnt = 0;
    memset(head, 0, (n + 1) * sizeof(int));
}

void add(int a, int b) {
    to[++cnt] = b;
    nxt[cnt] = head[a];
    head[a] = cnt;
}

void dfs_size(int u, int fa) {
    sz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs_size(v, u);
        sz[u] += sz[v];
    }
}

void dfs_dp(int u, int fa) {
    dp[u] = (dp[fa] + 2 * sz[u] - 1) % MOD;   // dp[0] 默认为 0，根结点也适用
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs_dp(v, u);
    }
}

void solve() {
    cin >> n;
    init();
    for (int i = 1; i <= n; ++i) {
        int l, r;
        cin >> l >> r;
        if (l) {
            add(i, l); add(l, i);
            add(i, r); add(r, i);
        }
    }

    dfs_size(1, 0);
    dp[0] = 0;                // 虚拟结点 0，总时间为 0
    dfs_dp(1, 0);

    for (int i = 1; i <= n; ++i)
        cout << dp[i] << " \n"[i == n];
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int t; cin >> t;
    while (t--) solve();
}
