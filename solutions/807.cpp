#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1 << 20;
const int INF = 0x3f3f3f3f;
int n, q;
int dist[21][21];
int l[21], r[21];
int dp[MAXN][21];

void solve() {
    cin >> n >> q;

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            dist[i][j] = 1;

    for (int t = 0; t < q; ++t) {
        int pos;
        char op;
        cin >> pos >> op;
        --pos;
        if (op == '+') {
            r[pos]++;
            for (int j = 0; j < n; ++j)
                dist[pos][j] = max(dist[pos][j], r[pos] - l[j] + 1);
        } else {
            l[pos]++;
            for (int i = 0; i < n; ++i)
                dist[i][pos] = max(dist[i][pos], r[i] - l[pos] + 1);
        }
    }

    for (int mask = 0; mask < (1 << n); ++mask)
        for (int i = 0; i < n; ++i)
            dp[mask][i] = INF;

    for (int i = 0; i < n; ++i)
        dp[1 << i][i] = 1;

    int full = (1 << n) - 1;
    for (int mask = 1; mask <= full; ++mask) {
        for (int i = 0; i < n; ++i) {
            if (!(mask & (1 << i))) continue;
            for (int j = 0; j < n; ++j) {
                if (mask & (1 << j)) continue;
                int nxt = mask | (1 << j);
                dp[nxt][j] = min(dp[nxt][j], dp[mask][i] + dist[i][j]);
            }
        }
    }

    int ans = INF;
    for (int i = 0; i < n; ++i)
        ans = min(ans, dp[full][i] + r[i]);

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
