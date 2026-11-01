#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 24;
const int MAXS = 1 << 24;
int n, N;
int a[MAXN][MAXN];
i64 dp[MAXS];
i64 dfs(int mask) {
    if (mask == (1 << N) - 1) return 0;
    if (dp[mask] != -1) return dp[mask];
    int first = -1;
    for (int i = 0; i < N; ++i) {
        if (!(mask & (1 << i))) {
            first = i;
            break;
        }
    }
    i64 best = -4e18;
    for (int i = first + 1; i < N; ++i) {
        if (mask & (1 << i)) continue;
        for (int j = i + 1; j < N; ++j) {
            if (mask & (1 << j)) continue;
            int nmask = mask | (1 << first) | (1 << i) | (1 << j);
            i64 sum = a[first][i] + a[first][j] + a[i][j];
            best = max(best, sum + dfs(nmask));
        }
    }
    return dp[mask] = best;
}
void solve() {
    cin >> n;
    N = 3 * n;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            cin >> a[i][j];
    for (int i = 0; i < (1 << N); ++i) dp[i] = -1;
    cout << dfs(0) << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
