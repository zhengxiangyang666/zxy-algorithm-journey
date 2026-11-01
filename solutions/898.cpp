#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
const int MAXB = 30;
int n;
vector<pair<int,int>> g[MAXN];
int dep[MAXN], val[MAXN];
int ch[2][MAXN * 32][2];
int cnt[2][MAXN * 32];
int idx[2];
int sz[2];
void initTrie() {
    for (int t = 0; t < 2; ++t) {
        for (int i = 0; i <= idx[t]; ++i) {
            ch[t][i][0] = ch[t][i][1] = 0;
            cnt[t][i] = 0;
        }
        idx[t] = 0;
        sz[t] = 0;
    }
}

// 插入数字 x 到第 t 棵 Trie
void insert(int t, int x) {
    int p = 0;
    for (int i = MAXB; i >= 0; --i) {
        int b = (x >> i) & 1;
        if (!ch[t][p][b]) ch[t][p][b] = ++idx[t];
        p = ch[t][p][b];
        cnt[t][p]++;
    }
    sz[t]++;
}

// 从第 t 棵 Trie 删除数字 x（前提：x 一定存在）
void erase(int t, int x) {
    int p = 0;
    for (int i = MAXB; i >= 0; --i) {
        int b = (x >> i) & 1;
        p = ch[t][p][b];
        cnt[t][p]--;
    }
    sz[t]--;
}

// 在第 t 棵 Trie 中查询与 x 异或的最大值
int query(int t, int x) {
    int p = 0, res = 0;
    for (int i = MAXB; i >= 0; --i) {
        int b = (x >> i) & 1;
        int want = b ^ 1;
        if (ch[t][p][want] && cnt[t][ch[t][p][want]] > 0) {
            res |= (1 << i);
            p = ch[t][p][want];
        } else {
            p = ch[t][p][b];
        }
    }
    return res;
}

// DFS 预处理深度和前缀异或
void dfs(int u, int fa) {
    for (auto [v, w] : g[u]) {
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        val[v] = val[u] ^ w;
        dfs(v, u);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) g[i].clear();
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    dep[1] = 0;
    val[1] = 0;
    dfs(1, 0);

    initTrie();
    for (int u = 1; u <= n; ++u) {
        insert(dep[u] % 2, val[u]);
    }

    int stand = 0;   // 操作1累积的异或值
    int q;
    cin >> q;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int y;
            cin >> y;
            stand ^= y;
        } else {
            int v, x;
            cin >> v >> x;

            int t = dep[v] % 2;
            int other = 1 - t;
            int ans = 0;

            // 情况A：同组（深度奇偶性相同，stand 抵消）
            // 查询键 = val[v] ^ x
            erase(t, val[v]);                       // 排除 v 自己
            if (sz[t] > 0) {
                ans = max(ans, query(t, val[v] ^ x));
            }
            insert(t, val[v]);                      // 恢复 v

            // 情况B：异组（深度奇偶性不同，stand 生效一次）
            // 查询键 = val[v] ^ x ^ stand
            if (sz[other] > 0) {
                ans = max(ans, query(other, val[v] ^ x ^ stand));
            }

            cout << ans << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
