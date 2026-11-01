#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int NEG = -1e9;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<int> dp(m + 1, NEG);
    dp[0] = 0;
    int points = 0;

    for (int i = 1; i <= n; ++i) {
        int r;
        cin >> r;

        if (r == 0) {
            ++points;
            for (int j = points; j >= 0; --j) {
                int best = NEG;
                if (j <= points - 1) best = max(best, dp[j]);
                if (j >= 1) best = max(best, dp[j - 1]);
                dp[j] = best;
            }
        } else if (r > 0) {
            for (int j = 0; j <= points; ++j) {
                if (dp[j] != NEG && (points - j) >= r) ++dp[j];
            }
        } else {
            int need = -r;
            for (int j = 0; j <= points; ++j) {
                if (dp[j] != NEG && j >= need) ++dp[j];
            }
        }
    }

    int ans = 0;
    for (int j = 0; j <= m; ++j) ans = max(ans, dp[j]);
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int NEG = -1e9;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<int> dp(m + 1, NEG);
    vector<int> d(m + 2, 0);
    dp[0] = 0;
    int points = 0;

    for (int i = 1; i <= n; ++i) {
        int r;
        cin >> r;

        if (r == 0) {
            int sum = 0;
            for (int j = 0; j <= points; ++j) {
                sum += d[j];
                if (dp[j] != NEG) dp[j] += sum;
            }
            for (int j = 0; j <= points + 1; ++j) d[j] = 0;

            ++points;
            for (int j = points; j >= 0; --j) {
                int best = NEG;
                if (j <= points - 1) best = max(best, dp[j]);
                if (j >= 1) best = max(best, dp[j - 1]);
                dp[j] = best;
            }
        } else if (r > 0) {
            int R = points - r;
            if (R >= 0) {
                ++d[0];
                --d[R + 1];
            }
        } else {
            int need = -r;
            if (need <= points) {
                ++d[need];
                --d[points + 1];
            }
        }
    }

    int sum = 0;
    for (int j = 0; j <= points; ++j) {
        sum += d[j];
        if (dp[j] != NEG) dp[j] += sum;
    }

    int ans = 0;
    for (int j = 0; j <= m; ++j) ans = max(ans, dp[j]);
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
