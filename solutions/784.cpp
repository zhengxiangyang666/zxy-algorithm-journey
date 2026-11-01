#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 2005;

int n;
int head[MAXN], to[MAXN], nxt[MAXN], tot;
int val[MAXN], fa[MAXN];
i64 rem[MAXN][MAXN];
i64 ans;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u) {
    i64 sum = 0;
    if (head[u] == 0) sum = (i64)1e13;

    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        dfs(v);
        sum += val[v];
        for (int d = 1; d <= n; ++d)
            rem[u][d] += rem[v][d - 1];
    }

    rem[u][0] = max(0LL, sum - val[u]);

    if (sum < val[u]) {
        i64 need = val[u] - sum;
        for (int d = 1; d <= n; ++d) {
            if (rem[u][d] >= need) {
                rem[u][d] -= need;
                ans += 1LL * d * need;
                need = 0;
                break;
            } else {
                ans += 1LL * d * rem[u][d];
                sum += rem[u][d];
                rem[u][d] = 0;
                need = val[u] - sum;
            }
        }
    }
}

void solve() {
    ans = 0;
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        fill(rem[i], rem[i] + n + 1, 0);
    }
    for (int i = 1; i <= n; ++i) cin >> val[i];
    for (int i = 2; i <= n; ++i) {
        cin >> fa[i];
        addEdge(fa[i], i);
    }
    dfs(1);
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
