#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 toInt(const string& s, int l, int r) {
    i64 x = 0;
    for (int i = l; i <= r; ++i) x = x * 10 + (s[i] - '0');
    return x;
}

void solve() {
    int n;
    string s;
    cin >> n >> s;

    i64 ans = LLONG_MAX;

    // 枚举合并位置 pos（将 s[pos] 和 s[pos+1] 合成一个数）
    for (int pos = 0; pos < n - 1; ++pos) {
        vector<i64> nums;
        int i = 0;
        while (i < n) {
            if (i == pos) {
                nums.push_back(toInt(s, i, i + 1));
                i += 2;
            } else {
                nums.push_back(s[i] - '0');
                ++i;
            }
        }

        int m = (int)nums.size();  // m = n-1
        vector<vector<i64>> dp(m, vector<i64>(m, 0));

        for (int i = 0; i < m; ++i) dp[i][i] = nums[i];

        for (int len = 2; len <= m; ++len) {
            for (int i = 0; i + len - 1 < m; ++i) {
                int j = i + len - 1;
                dp[i][j] = LLONG_MAX;
                for (int k = i; k < j; ++k) {
                    i64 left = dp[i][k];
                    i64 right = dp[k + 1][j];
                    dp[i][j] = min(dp[i][j], left + right);
                    dp[i][j] = min(dp[i][j], left * right);
                }
            }
        }

        ans = min(ans, dp[0][m - 1]);
    }

    cout << ans << endl;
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
