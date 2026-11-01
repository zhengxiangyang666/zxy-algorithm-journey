#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;
const i64 INF = 1000000000000000000LL;

int n;
int L[MAXN], R[MAXN];
pair<i64, int> dp[MAXN][2];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> L[i];
    }
    for (int i = 1; i <= n; ++i) {
        cin >> R[i];
    }

    dp[1][0] = {1, 1};
    dp[1][1] = {1, 1};

    for (int i = 2; i <= n; ++i) {
        if (R[i] - L[i] > 1) {
            i64 mn = min(dp[i - 1][0].first, dp[i - 1][1].first);
            dp[i][0] = {mn + 1, 1};
            dp[i][1] = {mn + 1, 1};
            continue;
        }

        dp[i][0] = {INF, 0};
        dp[i][1] = {INF, 0};

        for (int j = 0; j <= 1; ++j) {
            int v = (j == 0 ? L[i] : R[i]);
            for (int k = 0; k <= 1; ++k) {
                int pv = (k == 0 ? L[i - 1] : R[i - 1]);
                i64 ps = dp[i - 1][k].first;
                int pl = dp[i - 1][k].second;
                if (v == pv) {
                    i64 ns = ps + 2LL * pl + 1;
                    int nl = pl + 1;
                    if (ns < dp[i][j].first) {
                        dp[i][j] = {ns, nl};
                    }
                } else {
                    i64 ns = ps + 1;
                    if (ns < dp[i][j].first) {
                        dp[i][j] = {ns, 1};
                    }
                }
            }
        }
    }

    cout << min(dp[n][0].first, dp[n][1].first) << endl;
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
