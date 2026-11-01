#include <bits/stdc++.h>
using namespace std;

const int INF = 0x3f3f3f3f;
const int MAXK = 1 << 16;
const int mv[9] = {1, 2, 4, 8, 3, 12, 5, 10, 15};

int q, m, s;
int a[4], cost[9];
int dp[16][MAXK];
char ss[4];

int dfs(int j, int k) {
    if ((k & s) == s) return 0;
    if (dp[j][k] != -1) return dp[j][k];
    dp[j][k] = INF;
    int res = INF;
    for (int t = 0; t < 9; ++t) {
        int nj = j ^ mv[t];
        int nk = k | (1 << nj);
        res = min(res, cost[t] + dfs(nj, nk));
    }
    return dp[j][k] = res;
}

void solve() {
    cin >> q >> a[0] >> a[1] >> a[2] >> a[3];
    for (int t = 0; t < 4; ++t) cost[t] = a[0];
    cost[4] = cost[5] = a[1];
    cost[6] = cost[7] = a[2];
    cost[8] = a[3];

    while (q--) {
        cin >> m;
        s = 0;
        for (int i = 0; i < m; ++i) {
            int t = 0;
            for (int r = 0; r < 2; ++r) {
                cin >> ss;
                for (int c = 0; c < 2; ++c)
                    t |= (ss[c] - '0') << (r * 2 + c);
            }
            s |= 1 << (15 ^ t);
        }
        memset(dp, -1, sizeof(dp));
        cout << dfs(0, 0) << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
