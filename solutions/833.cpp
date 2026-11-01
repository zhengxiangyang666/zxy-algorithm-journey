#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const i64 NEG = -(1LL << 60);

int n;
char a[2][MAXN];
i64 dp[MAXN][5];

bool check(char x, char y, char z) {
    return ((x == 'A') + (y == 'A') + (z == 'A') >= 2);
}

void solve() {
    cin >> n;
    string s1, s2;
    cin >> s1 >> s2;
    for (int i = 1; i <= n; ++i) {
        a[0][i] = s1[i - 1];
        a[1][i] = s2[i - 1];
    }

    for (int i = 0; i <= n; ++i)
        for (int j = 0; j < 5; ++j)
            dp[i][j] = NEG;

    dp[0][0] = 0;
    if (n >= 2) {
        dp[2][1] = check(a[0][1], a[0][2], a[1][1]);
        dp[2][3] = check(a[0][1], a[1][2], a[1][1]);
    }

    for (int i = 3; i <= n; ++i) {
        dp[i][0] = max({dp[i - 3][0] + check(a[0][i - 2], a[0][i - 1], a[0][i]) + check(a[1][i - 2], a[1][i - 1], a[1][i]),
                        dp[i - 1][1] + check(a[0][i], a[1][i - 1], a[1][i]),
                        dp[i - 1][3] + check(a[0][i], a[0][i - 1], a[1][i])});
        dp[i][1] = max({dp[i - 2][0] + check(a[0][i], a[0][i - 1], a[1][i - 1]),
                        dp[i - 1][4] + check(a[0][i - 2], a[0][i - 1], a[0][i])});
        dp[i][2] = dp[i - 2][3] + check(a[0][i - 2], a[0][i - 1], a[0][i]);
        dp[i][3] = max({dp[i - 2][0] + check(a[0][i - 1], a[1][i - 1], a[1][i]),
                        dp[i - 1][2] + check(a[1][i - 2], a[1][i - 1], a[1][i])});
        dp[i][4] = dp[i - 2][1] + check(a[1][i - 2], a[1][i - 1], a[1][i]);
    }

    cout << dp[n][0] << endl;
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
