#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int INF = 0x3f3f3f3f;

int n, m;
vector<vector<int>> a;
vector<vector<int>> dp;

int cost(int mask, int col) {
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        int bit = (mask >> i) & 1;
        if (bit != a[i][col]) ++cnt;
    }
    return cnt;
}

bool check(int left, int right) {
    if (n == 2）
        int sum = ((left & 1) ? 1 : 0) + ((left & 2) ? 1 : 0) +
                  ((right & 1) ? 1 : 0) + ((right & 2) ? 1 : 0);
        return (sum & 1);
    } else { // n == 3
        // 两对相邻行 (0,1) 和 (1,2)
        int sum1 = ((left & 1) ? 1 : 0) + ((left & 2) ? 1 : 0) +
                   ((right & 1) ? 1 : 0) + ((right & 2) ? 1 : 0);
        int sum2 = ((left & 2) ? 1 : 0) + ((left & 4) ? 1 : 0) +
                   ((right & 2) ? 1 : 0) + ((right & 4) ? 1 : 0);
        return (sum1 & 1) && (sum2 & 1);
    }
}

void solve() {
    cin >> n >> m;

    a.assign(n, vector<int>(m));
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        for (int j = 0; j < m; ++j) {
            a[i][j] = s[j] - '0';
        }
    }

    if (n >= 4) {
        cout << -1 << endl;
        return;
    }
    if (n == 1) {
        cout << 0 << endl;
        return;
    }

    int full = (1 << n) - 1;
    dp.assign(m, vector<int>(full + 1, INF));

    for (int mask = 0; mask <= full; ++mask) {
        dp[0][mask] = cost(mask, 0);
    }

    for (int col = 1; col < m; ++col) {
        for (int now = 0; now <= full; ++now) {
            int best = INF;
            for (int before = 0; before <= full; ++before) {
                if (check(before, now)) {
                    best = min(best, dp[col - 1][before] + cost(now, col));
                }
            }
            dp[col][now] = best;
        }
    }

    int ans = INF;
    for (int mask = 0; mask <= full; ++mask) {
        ans = min(ans, dp[m - 1][mask]);
    }
    cout << (ans == INF ? -1 : ans) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
