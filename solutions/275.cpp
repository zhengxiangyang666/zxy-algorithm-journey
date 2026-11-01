#include <iostream>
#include <cstring>
using namespace std;
typedef long long ll;
const int N = 200005;

int head[N], nxt[2 * N], to[2 * N], idx;
int siz[N], sub[N];   // sub[u]: 以1为根时，u的子树内满足siz>=k的节点数
int ans[N];           // ans[u]: 以u为根时的答案 |S_u|
int n, k, t;

void add(int u, int v) {
    to[++idx] = v;
    nxt[idx] = head[u];
    head[u] = idx;
}

void dfs(int u, int f) {
    siz[u] = 1;
    sub[u] = 0;
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        dfs(v, u);
        siz[u] += siz[v];
        sub[u] += sub[v];
    }
    if (siz[u] >= k) sub[u]++;   // 自身满足条件，计入
}

void dp(int u, int f) {
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        // 从 u 转移到 v
        ans[v] = ans[u];
        if (siz[v] < k) ans[v]++;        // v 的子树变大，新增贡献
        if (n - siz[v] < k) ans[v]--;    // u 的子树变小，可能失去贡献
        dp(v, u);
    }
}

void solve() {
    cin >> n >> k;
    // 初始化
    idx = 0;
    for (int i = 1; i <= n; i++) head[i] = 0;
    // 读入边
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    // 第一次 dfs，以 1 为根
    dfs(1, 0);
    // 根为 1 的答案
    ans[1] = sub[1];
    // 换根 dp
    dp(1, 0);
    // 求和
    ll total = 0;
    for (int i = 1; i <= n; i++) total += ans[i];
    cout << total << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
