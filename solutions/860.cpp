#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 505;
const int INF = 1e9;

int dp[MAXN][MAXN][MAXN];

void solve() {
    int n;
    string s;
    cin >> n >> s;
    s = " " + s;

    for (int i = 1; i <= n + 1; ++i)
        for (int j = 0; j <= i; ++j)
            for (int k = 0; k <= j; ++k)
                dp[i][j][k] = INF;

    if (s[1] != 'T') dp[1][1][1] = 1;
    if (s[1] != 'F') dp[1][0][0] = 0;

    for (int i = 1; i <= n; ++i) {
        char c = s[i];
        for (int j = 0; j <= i; ++j) {
            for (int k = 0; k <= j; ++k) {
                if (dp[i][j][k] == INF) continue;
                int D = dp[i][j][k];

                if (c != 'T') {
                    int nj = j + 1;
                    int nk = max(0, k + 1);
                    int nD = max(D, nk);
                    if (nD < dp[i + 1][nj][nk])
                        dp[i + 1][nj][nk] = nD;
                }

                if (c != 'F') {
                    int nj = j;
                    int nk = max(0, k - 1);
                    int nD = max(D, nk);
                    if (nD < dp[i + 1][nj][nk])
                        dp[i + 1][nj][nk] = nD;
                }
            }
        }
    }

    int ans = 0;
    for (int j = 0; j <= n; ++j) {
        for (int k = 0; k <= j; ++k) {
            if (dp[n + 1][j][k] == INF) continue;
            ans = max(ans, j - dp[n + 1][j][k]);
        }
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

滚动数组版本
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 505;
const int INF = 1e9;

int dp[2][MAXN][MAXN];

void solve() {
    int n;
    string s;
    cin >> n >> s;
    s = " " + s;

    for (int j = 0; j <= n; ++j)
        for (int k = 0; k <= j; ++k)
            dp[0][j][k] = dp[1][j][k] = INF;

    int now = 0;

    if (s[1] != 'T') dp[now][1][1] = 1;
    if (s[1] != 'F') dp[now][0][0] = 0;

    for (int i = 2; i <= n; ++i) {
        for (int j = 0; j <= n; ++j)
            for (int k = 0; k <= j; ++k)
                dp[now ^ 1][j][k] = INF;

        char c = s[i];

        for (int j = 0; j <= i - 1; ++j) {
            for (int k = 0; k <= j; ++k) {
                if (dp[now][j][k] == INF) continue;
                int D = dp[now][j][k];

                if (c != 'T') {
                    int nj = j + 1;
                    int nk = max(0, k + 1);
                    int nD = max(D, nk);
                    if (nD < dp[now ^ 1][nj][nk])
                        dp[now ^ 1][nj][nk] = nD;
                }

                if (c != 'F') {
                    int nj = j;
                    int nk = max(0, k - 1);
                    int nD = max(D, nk);
                    if (nD < dp[now ^ 1][nj][nk])
                        dp[now ^ 1][nj][nk] = nD;
                }
            }
        }
        now ^= 1;
    }

    int ans = 0;
    for (int j = 0; j <= n; ++j) {
        for (int k = 0; k <= j; ++k) {
            if (dp[now][j][k] == INF) continue;
            ans = max(ans, j - dp[now][j][k]);
        }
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
