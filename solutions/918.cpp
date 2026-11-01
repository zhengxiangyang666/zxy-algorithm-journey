#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
const int MAXM = 200005;
const i64 INF = 1e18;
const i64 MOD = 998244353;
int n, m, U;
string st;
i64 dis[MAXN];
int in[MAXN], out[MAXN], iin[MAXN];
i64 inv[MAXN];
i64 dp[MAXN], cnt[MAXN];
int head1[MAXN], to1[MAXM], nxt1[MAXM], w1[MAXM], tot1;
int head2[MAXN], to2[MAXM], nxt2[MAXM], w2[MAXM], tot2;
void add(int u, int v, int w) {
    to1[++tot1] = v;
    w1[tot1] = w;
    nxt1[tot1] = head1[u];
    head1[u] = tot1;
    to2[++tot2] = u;
    w2[tot2] = w;
    nxt2[tot2] = head2[v];
    head2[v] = tot2;
}
i64 qpow(i64 x, i64 k) {
    i64 res = 1;
    while (k) {
        if (k & 1) res = res * x % MOD;
        x = x * x % MOD;
        k >>= 1;
    }
    return res;
}
void topo() {
    for (int i = 1; i <= n; ++i) dis[i] = INF;
    queue<int> q;
    q.push(U);
    dis[U] = 0;
    cnt[U] = 1;
    for (int i = 1; i <= n; ++i) iin[i] = out[i];
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int e = head2[u]; e; e = nxt2[e]) {
            int v = to2[e], w = w2[e];
            iin[v]--;
            if (iin[v] == 0) q.push(v);
            if (dis[v] > dis[u] + w) {
                dis[v] = dis[u] + w;
                cnt[v] = cnt[u];
            } else if (dis[v] == dis[u] + w) {
                cnt[v] = (cnt[v] + cnt[u]) % MOD;
            }
        }
    }
}
void DP() {
    for (int i = 1; i <= n; ++i) {
        if (st[i] == '0') {
            inv[i] = qpow(out[i], MOD - 2);
        } else {
            i64 total = 0;
            for (int e = head1[i]; e; e = nxt1[e]) {
                int v = to1[e], w = w1[e];
                if (dis[i] == dis[v] + w) {
                    total = (total + cnt[v]) % MOD;
                }
            }
            inv[i] = qpow(total, MOD - 2);
        }
    }
    for (int i = 1; i <= n; ++i) iin[i] = out[i];
    queue<int> q;
    q.push(U);
    for (int i = 1; i <= n; ++i) dp[i] = 0;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int e = head2[u]; e; e = nxt2[e]) {
            int v = to2[e], w = w2[e];
            iin[v]--;
            if (iin[v] == 0) q.push(v);

            if (st[v] == '1' && dis[v] != dis[u] + w) continue;

            if (st[v] == '0') {
                dp[v] = (dp[v] + (dp[u] + w) % MOD * inv[v]) % MOD;
            } else {
                dp[v] = (dp[v] + cnt[u] * (dp[u] + w) % MOD * inv[v]) % MOD;
            }
        }
    }
}

void solve() {
    cin >> n >> m >> U >> st;
    st = ' ' + st;

    tot1 = tot2 = 0;
    for (int i = 1; i <= n; ++i) {
        head1[i] = head2[i] = 0;
        in[i] = out[i] = 0;
    }

    for (int i = 1; i <= m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        in[v]++;
        out[u]++;
        add(u, v, w);
    }

    topo();
    DP();

    for (int i = 1; i <= n; ++i) {
        cout << dp[i] << (i == n ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
