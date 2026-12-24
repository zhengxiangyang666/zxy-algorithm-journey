#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 5;
const int INF = 1e6;
int counter[MAXN][31];
int a[MAXN], f[MAXN];
int last;

bool has(int x, int y) {
    for (int t = 1; t <= counter[x][0]; t++)
        if (counter[x][t] == y) return true;
    return false;
}

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) {
        cin >> counter[i][0];
        for (int j = 1; j <= counter[i][0]; j++) cin >> counter[i][j];
    }
    for (int i = 1; i <= m; i++) cin >> a[i];
    for (int i = 0; i <= n; i++) f[i] = INF;
    f[0] = 0;
    last = 0;
    for (int i = 1; i <= m; i++) {
        int cur = a[i];
        int cost = f[0];
        f[0] = INF;
        for (int j = 1; j <= counter[last][0]; j++) {
            int y = counter[last][j];
            if (has(cur, y)) continue;
            if (has(y, cur)) cost = min(cost, f[y]);
            else f[0] = min(f[0], f[y]);
            f[y] = INF;
        }
        f[0] = min(f[0], cost + 1);
        for (int j = 1; j <= counter[cur][0]; j++)
            f[counter[cur][j]] = min(f[counter[cur][j]], cost + 1);
        last = cur;
    }
    int ans = f[0];
    for (int j = 1; j <= counter[last][0]; j++) ans = min(ans, f[counter[last][j]]);
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
