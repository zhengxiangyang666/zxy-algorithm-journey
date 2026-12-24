#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 305, MA = 60005;

struct E { int v, a, b; };
vector<E> g[MAXN];
int n, m, T, dp[MAXN][MA];

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) g[i].clear();
    for (int i = 0; i < m; i++) { int u, v, a, b; cin >> u >> v >> a >> b; g[u].push_back({v, a, b}); }
    int S = 200 * (n - 1);
    for (int v = 1; v <= n; v++)
        for (int s = 0; s <= S; s++) dp[v][s] = 1e9;
    dp[1][0] = 0;
    for (int s = 0; s <= S; s++)
        for (int u = 1; u <= n; u++) {
            if (dp[u][s] >= 1e9) continue;
            for (E e : g[u]) {
                int ns = s + e.a;
                if (ns > S) continue;
                dp[e.v][ns] = min(dp[e.v][ns], dp[u][s] + e.b);
            }
        }
    i64 ba = -1, bb = 0;
    for (int s = 0; s <= S; s++) {
        if (dp[n][s] >= 1e9) continue;
        if (ba < 0 || (i64)s * dp[n][s] < ba * bb) ba = s, bb = dp[n][s];
    }
    cout << ba << ' ' << bb << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> T;
    while (T--) solve();
    return 0;
}
