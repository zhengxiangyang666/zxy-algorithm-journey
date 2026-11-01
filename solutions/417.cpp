#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, x, s;
        cin >> n >> x >> s;
        string u;
        cin >> u;
        int tot = x * s;

        // dp[i][e] = 处理完前 i 个人后，恰好有 e 张空桌时的最大已坐人数
        vector<vector<int>> dp(n + 1, vector<int>(x + 1, -1));
        dp[0][x] = 0;

        for (int i = 0; i < n; ++i) {
            char c = u[i];
            for (int e = 0; e <= x; ++e) {
                if (dp[i][e] == -1) continue;
                int rem = tot - dp[i][e] - e * s;

                // 不坐
                dp[i + 1][e] = max(dp[i + 1][e], dp[i][e]);

                if (c == 'I') {
                    if (e > 0)
                        dp[i + 1][e - 1] = max(dp[i + 1][e - 1], dp[i][e] + 1);
                } else if (c == 'E') {
                    if (rem > 0)
                        dp[i + 1][e] = max(dp[i + 1][e], dp[i][e] + 1);
                } else { // 'A'
                    if (e > 0)
                        dp[i + 1][e - 1] = max(dp[i + 1][e - 1], dp[i][e] + 1);
                    if (rem > 0)
                        dp[i + 1][e] = max(dp[i + 1][e], dp[i][e] + 1);
                }
            }
        }

        int ans = 0;
        for (int e = 0; e <= x; ++e)
            ans = max(ans, dp[n][e]);
        cout << ans << "\n";
    }
    return 0;
}
